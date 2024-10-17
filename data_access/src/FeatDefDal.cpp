#include "dal/FeatDefDal.hpp"

namespace dataAccess
{
    const std::string FEAT_DEF_TABLE_NAME = "feature";

    std::unordered_map<std::string, std::string> FeatDefDal::jsonToMap(const std::string &jsonString)
    {
        nlohmann::json jsonObject = nlohmann::json::parse(jsonString);
        std::unordered_map<std::string, std::string> resultMap;
        for (auto &item : jsonObject.items())
        {
            resultMap[item.key()] = item.value();
        }
        return resultMap;
    }

    std::list<std::unordered_map<std::string, std::string>> FeatDefDal::jsonToArrayOfMaps(const std::string &jsonString)
    {
        nlohmann::json jsonObject = nlohmann::json::parse(jsonString);
        std::list<std::unordered_map<std::string, std::string>> resultList;
        for (auto &arrayItem : jsonObject)
        {
            std::unordered_map<std::string, std::string> mapItem;
            for (auto item : arrayItem.items())
            {
                mapItem[item.key()] = item.value();
            }
            resultList.push_back(mapItem);
        }
        return resultList;
    }

    int FeatDefDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[productId] INTEGER,"
                       "[name] VARCHAR(50),"
                       "[identifier] VARCHAR(50),"
                       "[dataType] VARCHAR(50),"
                       "[dataTypeName] VARCHAR(50),"
                       "[dataSpecs] VARCHAR(1000),"
                       "[dataSpecsList] VARCHAR(1000),"
                       "[rwFlag] VARCHAR(50),"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            _database_ptr->exec(sql);
            return SQLite::OK;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create feature table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<FeatDefModel> FeatDefDal::getData()
    {
        std::vector<FeatDefModel> feats;
        try
        {
            std::string sql = "select * from " + _tableName;
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                FeatDefModel category;
                category.id = query.getColumn(0);
                category.name = query.getColumn(2).getString();
                category.description = query.getColumn(4).getString();
                category.createDateTime = query.getColumn(5).getString();
                feats.push_back(category);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get feature", "all", "failure", e.what());
        }

        return feats;
    }

    std::vector<FeatDefModel> FeatDefDal::getDataByProductId(const uint32_t &productId)
    {
        std::vector<FeatDefModel> feats;
        try
        {
            std::string sql = "select * from " + _tableName + " where productId=:productId";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":productId", productId);
            while (query.executeStep())
            {
                FeatDefModel feat;
                feat.id = query.getColumn(0);
                feat.productId = query.getColumn(1);
                feat.name = query.getColumn(2).getString();
                feat.identifier = query.getColumn(3).getString();
                feat.dataType = query.getColumn(4).getString();
                feat.dataTypeName = query.getColumn(5).getString();
                feat.dataSpecs = jsonToMap(query.getColumn(6).getString());
                feat.dataSpecsList = jsonToArrayOfMaps(query.getColumn(7).getString());
                feats.push_back(feat);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get feature", "productId " + productId, "failure", e.what());
        }

        return feats;
    }

    bool FeatDefDal::getButton(const uint32_t &productId, FeatDefModel &feat)
    {
        try
        {
            std::string sql = "select * from " + _tableName + " where productId=:productId and identifier='button'";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":productId", productId);
            while (query.executeStep())
            {
                feat.id = query.getColumn(0);
                feat.productId = query.getColumn(1);
                feat.dataSpecsList = jsonToArrayOfMaps(query.getColumn(7).getString());
                return true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get button config", "productId " + productId, "failure", e.what());
        }

        return false;
    }

    std::vector<FeatDefModel> FeatDefDal::getFeatDataOfScene(std::set<int> prodSet)
    {
        std::vector<FeatDefModel> feats;
        std::string pids = std::accumulate(std::next(prodSet.begin()), prodSet.end(),
                                           std::to_string(*prodSet.begin()),
                                           [](const std::string &a, int b)
                                           {
                                               return a + ',' + std::to_string(b);
                                           });
        if (!prodSet.empty())
        {
            try
            {
                std::string sql = "select * from " + _tableName + " where productId in (" + pids + ")";
                SQLite::Statement query(getHandle(), sql);
                while (query.executeStep())
                {
                    FeatDefModel feat;
                    feat.id = query.getColumn(0);
                    feat.productId = query.getColumn(1);
                    feat.identifier = query.getColumn(3).getString();
                    feat.dataType = query.getColumn(4).getString();
                    feat.dataSpecs = jsonToMap(query.getColumn(6).getString());
                    feat.dataSpecsList = jsonToArrayOfMaps(query.getColumn(7).getString());
                    feats.push_back(feat);
                }
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("get feature of scene", "productIds " + pids, "failure", e.what());
            }
        }

        return feats;
    }

    bool FeatDefDal::getDataById(const uint32_t &id, FeatDefModel &feat)
    {
        bool hasData = false;
        try
        {
            std::string sql = "select * from " + _tableName + " where id = :id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);

            if (query.executeStep())
            {
                feat.id = query.getColumn(0);
                feat.productId = query.getColumn(1);
                feat.name = query.getColumn(2).getString();
                feat.identifier = query.getColumn(3).getString();
                feat.dataType = query.getColumn(4).getString();
                feat.dataTypeName = query.getColumn(5).getString();
                feat.dataSpecs = jsonToMap(query.getColumn(6).getString());
                feat.dataSpecsList = jsonToArrayOfMaps(query.getColumn(7).getString());
                feat.rwFlag = query.getColumn(8).getString();
                hasData = true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get feature", "featureId " + id, "failure", e.what());
        }

        return hasData;
    }

    bool FeatDefDal::insertData(const FeatDefModel &data)
    {
        try
        {
            nlohmann::json specsJsonStr = data.dataSpecs;
            nlohmann::json specsListJsonStr = data.dataSpecsList;
            std::string sql = "INSERT INTO " + _tableName;
            sql.append("(productId,name,identifier,dataType,dataTypeName,dataSpecs,dataSpecsList,rwFlag,description) VALUES");
            sql.append("(:productId,:name,:identifier,:dataType,:dataTypeName,:dataSpecs,:dataSpecsList,:rwFlag,:description)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":productId", data.productId);
            query.bind(":name", data.name);
            query.bind(":identifier", data.identifier);
            query.bind(":dataType", data.dataType);
            query.bind(":dataTypeName", data.dataTypeName);
            query.bind(":dataSpecs", specsJsonStr.dump());
            query.bind(":dataSpecsList", specsListJsonStr.dump());
            query.bind(":rwFlag", data.rwFlag);
            query.bind(":description", data.description);
            query.execTheReturnRowId();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert feature", "name " + data.name, "failure", e.what());
            return false;
        }
    }

    bool FeatDefDal::updateData(const FeatDefModel &data)
    {
        try
        {
            nlohmann::json specsJsonStr = data.dataSpecs;
            nlohmann::json specsListJsonStr = data.dataSpecsList;
            std::string sql = "UPDATE " + _tableName + " set name=:name,productId=:productId,identifier=:identifier,dataType=:dataType,dataTypeName=:dataTypeName,";
            sql.append("dataSpecs=:dataSpecs,dataSpecsList=:dataSpecsList,rwFlag=:rwFlag,description=:description where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":productId", data.productId);
            query.bind(":name", data.name);
            query.bind(":identifier", data.identifier);
            query.bind(":dataType", data.dataType);
            query.bind(":dataTypeName", data.dataTypeName);
            query.bind(":dataSpecs", specsJsonStr.dump());
            query.bind(":dataSpecsList", specsListJsonStr.dump());
            query.bind(":rwFlag", data.rwFlag);
            query.bind(":description", data.description);
            return query.exec() > 0;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update feature", "featureId " + data.id, "failure", e.what());
            return false;
        }
    }

    bool FeatDefDal::deleteData(const uint32_t &id)
    {
        try
        {
            std::string sql = "DELETE FROM " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete feature", "featureId " + id, "failure", e.what());
            return false;
        }
    }
}