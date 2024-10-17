#include "dal/InfraredDal.hpp"

namespace dataAccess
{
    const std::string INFRARED_TABLE_NAME = "infreared";

    int InfraredDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[deviceId] INTEGER,"
                       "[ctlAttr] VARCHAR(50),"
                       "[ctlAttrDesc] VARCHAR(80),"
                       "[ctlAttrValue] VARCHAR(50),"
                       "[command] VARCHAR(1000),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create infreared table", "database", "failure", e.what());
        }

        return SQLite::NOT_OK;
    }

    bool InfraredDal::checkDataExist(const uint32_t &deviceId, const std::string &ctlAttr)
    {
        std::string sql = "SELECT COUNT(*) FROM " + _tableName + " WHERE deviceId=:deviceId and ctlAttr=:ctlAttr";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":deviceId", deviceId);
        query.bind(":ctlAttr", ctlAttr);

        if (query.executeStep())
        {
            int count = query.getColumn(0);
            return count > 0;
        }
        return false; // Error occurred or data not found
    }

    std::string InfraredDal::getCommand(const uint32_t &deviceId, const std::string &ctlAttr)
    {
        std::string sql = "SELECT command FROM " + _tableName + " WHERE deviceId=:deviceId and ctlAttr=:ctlAttr";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":deviceId", deviceId);
        query.bind(":ctlAttr", ctlAttr);

        if (query.executeStep())
        {
            return query.getColumn(0).getString();
        }
        return "";
    }

    std::vector<InfraredModel> InfraredDal::getData(const uint32_t &deviceId)
    {
        std::vector<InfraredModel> irs;
        try
        {
            std::string sql = "select * from " + _tableName + " where deviceId=:deviceId";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", deviceId);
            while (query.executeStep())
            {
                InfraredModel data;
                data.id = query.getColumn(0);
                data.deviceId = query.getColumn(1);
                data.ctlAttr = query.getColumn(2).getString();
                data.ctlAttrDesc = query.getColumn(3).getString();
                data.ctlAttrValue = query.getColumn(4).getString();
                data.command = query.getColumn(5).getString();
                data.createTime = query.getColumn(6).getString();
                irs.push_back(std::move(data));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("ge infreared", "deviceId " + deviceId, "failure", e.what());
        }

        return irs;
    }

    bool InfraredDal::batchInsetData(const std::vector<InfraredModel> &irs)
    {
        SQLite::Transaction trans(getDatabase());
        try
        {
            for (const auto &ir : irs)
            {
                saveData(ir);
            }
            trans.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("batch insert infreared", "batch", "failure", e.what());
            trans.rollback();
        }
        return false;
    }

    bool InfraredDal::insertData(const InfraredModel &data)
    {
        try
        {
            std::string sql = "insert into " + _tableName;
            sql.append("(deviceId,ctlAttr,ctlAttrDesc,ctlAttrValue,command)");
            sql.append("values(:deviceId,:ctlAttr,:ctlAttrDesc,:ctlAttrValue,:command)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", data.deviceId);
            query.bind(":ctlAttr", data.ctlAttr);
            query.bind(":ctlAttrDesc", data.ctlAttrDesc);
            query.bind(":ctlAttrValue", data.ctlAttrValue);
            query.bind(":command", data.command);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert infreared", "desc " + data.ctlAttrDesc, "failure", e.what());
        }
        return false;
    }

    bool InfraredDal::updateData(const InfraredModel &data)
    {
        try
        {
            std::string sql = "update " + _tableName;
            sql.append(" set ctlAttrDesc=:ctlAttrDesc,");
            sql.append("ctlAttrValue=:ctlAttrValue,command=:command");
            sql.append("where deviceId=:deviceId and ctlAttr=:ctlAttr");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":deviceId", data.deviceId);
            query.bind(":ctlAttr", data.ctlAttr);
            query.bind(":ctlAttrDesc", data.ctlAttrDesc);
            query.bind(":ctlAttrValue", data.ctlAttrValue);
            query.bind(":command", data.command);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update infreared", "id " + data.id, "failure", e.what());
        }
        return false;
    }

    bool InfraredDal::deleteData(const uint32_t &id)
    {
        try
        {
            std::string sql = "delete from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete infreared", "id " + id, "failure", e.what());
        }
        return false;
    }

    bool InfraredDal::saveData(const InfraredModel &data)
    {
        try
        {
            bool exist = checkDataExist(data.deviceId, data.ctlAttr);
            return exist ? updateData(data) : insertData(data);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("save infreared", "desc " + data.ctlAttrDesc, "failure", e.what());
        }
        return false;
    }
}