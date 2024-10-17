#include "model/SpaceModel.hpp"
#include "dal/SpaceDal.hpp"

namespace dataAccess
{
    const std::string SPACE_TABLE_NAME = "space";

    int SpaceDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[parentId] INTEGER,"
                       "[name] VARCHAR(80),"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')))");

            _database_ptr->exec(sql);
            return SQLite::OK;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create space table", "database", "failure", e.what());
        }
        return SQLite::NOT_OK;
    }

    std::vector<SpaceModel> SpaceDal::getData()
    {
        std::vector<SpaceModel> spaces;
        try
        {
            std::string sql = "select * from " + _tableName;
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                SpaceModel space;
                space.id = query.getColumn(0);
                space.parentId = query.getColumn(1);
                space.name = query.getColumn(2).getString();
                space.description = query.getColumn(3).getString();
                space.createDateTime = query.getColumn(4).getString();
                spaces.push_back(std::move(space));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get space", "all", "failure", e.what());
        }

        return spaces;
    }

    bool SpaceDal::getSpaceById(const int &id, SpaceModel &space)
    {
        try
        {
            std::string sql = "select * from " + _tableName + "where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            while (query.executeStep())
            {
                space.id = query.getColumn(0);
                space.parentId = query.getColumn(1);
                space.name = query.getColumn(3).getString();
                space.description = query.getColumn(4).getString();
                space.createDateTime = query.getColumn(5).getString();
                return true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get space", "id " + id, "failure", e.what());
        }
        return false;
    }

    bool SpaceDal::insertData(const SpaceModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO " + _tableName + "(name,parentId,description) VALUES(:name,:parentId,:description)";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":parentId", data.parentId);
            query.bind(":description", data.description);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert space", "name " + data.name, "failure", e.what());
        }
        return false;
    }

    bool SpaceDal::updateData(const SpaceModel &data)
    {
        try
        {
            std::string sql = "UPDATE " + _tableName + " set name=:name, parentId=:parentId, description=:description where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":parentId", data.parentId);
            query.bind(":description", data.description);
            query.bind(":id", data.id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update space", "id " + data.id, "failure", e.what());
        }
        return false;
    }

    bool SpaceDal::deleteData(const int &id)
    {
        try
        {
            std::string sql = "delete from " + _tableName + " where id = :id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete space", "id " + id, "failure", e.what());
        }
        return false;
    }
}