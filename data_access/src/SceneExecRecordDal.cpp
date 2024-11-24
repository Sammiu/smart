#include "dal/SceneExecRecordDal.hpp"

namespace dataAccess
{
    const std::string SCENE_EXEC_RECORD_TABLE_NAME = "scene_exec_record";

    int SceneExecRecordDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[thingId] INTEGER,"
                       "[type] VARCHAR(50),"
                       "[attr] VARCHAR(50),"
                       "[success] INTEGER,"
                       "[dateTime] DATETIME DEFAULT(datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create scene exec record table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<SceneExecRecordModel> SceneExecRecordDal::getData(const int &pageSize, const int &lastId, const std::string &limitDate)
    {
        std::vector<SceneExecRecordModel> records;
        try
        {
            std::string sql = "SELECT ser.id, ser.thingId,s.name, s.icon, ser.type, ser.success, ser.datetime from " + _tableName;
            sql.append(" ser INNER JOIN scene s on ser.thingId = s.id");

            if (limitDate.empty() && lastId > 0)
            {
                sql.append(" where ser.id < :lastId");
            }
            else if (!limitDate.empty() && lastId > 0)
            {
                sql.append(" where ser.id < :lastId and ser.datetime >= :beginDatetime and ser.datetime <= :endDatetime");
            }
            else if (!limitDate.empty() && lastId == 0)
            {
                sql.append(" where ser.datetime >= :beginDatetime and ser.datetime <= :endDatetime");
            }

            sql.append(" ORDER by datetime desc limit :pageSize");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":pageSize", pageSize);
            if (!limitDate.empty())
            {
                auto beginDatetime = limitDate + " 00:00:00";
                auto endDatetime = limitDate + " 23:59:59";
                query.bind(":beginDatetime", beginDatetime);
                query.bind(":endDatetime", endDatetime);
            }
            if (lastId > 0)
            {
                query.bind(":lastId", lastId);
            }

            while (query.executeStep())
            {
                SceneExecRecordModel record;
                record.id = query.getColumn(0);
                record.thingId = query.getColumn(1);
                record.name = query.getColumn(2).getString();
                record.icon = query.getColumn(3).getString();
                record.type = query.getColumn(4).getString();
                record.success = query.getColumn(5).getBool();
                record.dateTime = query.getColumn(6).getString();
                records.push_back(record);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene exec record", "all", "failure", e.what());
        }
        return records;
    }

    int SceneExecRecordDal::getTotalCount(const int &lastId, const std::string &limitDate)
    {
        try
        {
            int total = 0;
            std::string sql = "SELECT count(id) as count FROM " + _tableName;
            if (limitDate.empty() && lastId > 0)
            {
                sql.append(" where id < :lastId");
            }
            else if (!limitDate.empty() && lastId > 0)
            {
                sql.append(" where id < :lastId and datetime >= :beginDatetime and datetime <= :endDatetime");
            }
            else if (!limitDate.empty() && lastId == 0)
            {
                sql.append(" where datetime >= :beginDatetime and datetime <= :endDatetime");
            }

            SQLite::Statement query(getHandle(), sql);
            if (!limitDate.empty())
            {
                auto beginDatetime = limitDate + " 00:00:00";
                auto endDatetime = limitDate + " 23:59:59";
                query.bind(":beginDatetime", beginDatetime);
                query.bind(":endDatetime", endDatetime);
            }
            if (lastId > 0)
            {
                query.bind(":lastId", lastId);
            }
            while (query.executeStep())
            {
                total = query.getColumn(0);
                break;
            }
            return total;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene exec record", "all", "failure", e.what());
            return 0;
        }
    }

    bool SceneExecRecordDal::insertData(const SceneExecRecordModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO " + _tableName + "(thingId,type,attr,success) VALUES(:thingId,:type,:attr,:success)";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":thingId", data.thingId);
            query.bind(":type", data.type);
            query.bind(":attr", data.attr);
            query.bind(":success", data.success);
            query.execTheReturnRowId();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert exec record", "type " + data.type, "failure", e.what());
            return false;
        }
    }
}
