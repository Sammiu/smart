#include "dal/PanelKeyLogDal.hpp"

namespace dataAccess
{
    const std::string PANEL_KEY_LOG_TABLE_NAME = "panel_key_log";

    int PanelKeyLogDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[thingId] INTEGER,"
                       "[number] VARCHAR(50),"
                       "[attr] VARCHAR(50),"
                       "[dateTime] DATETIME DEFAULT(datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create panel btn record table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<PanelKeyLogModel> PanelKeyLogDal::getLatestData(const int &deviceId)
    {
        std::vector<PanelKeyLogModel> logs;
        try
        {
            std::string sql = "SELECT * from " + _tableName;
            sql.append(" where thingId=:thingId ORDER by datetime desc limit 20");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":thingId", deviceId);
            while (query.executeStep())
            {
                PanelKeyLogModel keyLog;
                keyLog.id = query.getColumn(0);
                keyLog.thingId = query.getColumn(1);
                keyLog.number = query.getColumn(2).getString();
                keyLog.attr = query.getColumn(3).getString();
                keyLog.dateTime = query.getColumn(4).getString();
                logs.push_back(keyLog);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get panel key log", "all", "failure", e.what());
        }
        return logs;
    }

    std::vector<PanelKeyLogModel> PanelKeyLogDal::getData(const int &deviceId, const int &pageSize, const int &lastId, const std::string &limitDate)
    {
        std::vector<PanelKeyLogModel> logs;
        try
        {
            std::string sql = "SELECT * from " + _tableName + " where thingId=:thingId";
            if (lastId > 0)
                sql.append(" and id < :lastId");

            if (false == limitDate.empty())
                sql.append(" and datetime >= :beginDatetime and datetime <= :endDatetime");
            sql.append(" ORDER by datetime desc limit :pageSize");

            SQLite::Statement query(getHandle(), sql);
            query.bind(":thingId", deviceId);
            query.bind(":pageSize", pageSize);
            if (lastId > 0)
                query.bind(":lastId", lastId);

            if (!limitDate.empty())
            {
                auto beginDatetime = limitDate + " 00:00:00";
                auto endDatetime = limitDate + " 23:59:59";
                query.bind(":beginDatetime", beginDatetime);
                query.bind(":endDatetime", endDatetime);
            }

            while (query.executeStep())
            {
                PanelKeyLogModel keyLog;
                keyLog.id = query.getColumn(0);
                keyLog.thingId = query.getColumn(1);
                keyLog.number = query.getColumn(2).getString();
                keyLog.attr = query.getColumn(3).getString();
                keyLog.dateTime = query.getColumn(4).getString();
                logs.push_back(keyLog);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get panel key log", "all", "failure", e.what());
        }
        return logs;
    }

    int PanelKeyLogDal::getTotalCount(const int &deviceId, const int &lastId, const std::string &limitDate)
    {
        try
        {
            std::string sql = "SELECT count(id) as count FROM " + _tableName + " where thingId=:thingId";
            if (lastId > 0)
                sql.append(" and id < :lastId");

            if (!limitDate.empty())
                sql.append(" and datetime >= :beginDatetime and datetime <= :endDatetime");

            SQLite::Statement query(getHandle(), sql);
            query.bind(":thingId", deviceId);
            if (lastId > 0)
                query.bind(":lastId", lastId);

            if (!limitDate.empty())
            {
                auto beginDatetime = limitDate + " 00:00:00";
                auto endDatetime = limitDate + " 23:59:59";
                query.bind(":beginDatetime", beginDatetime);
                query.bind(":endDatetime", endDatetime);
            }
            while (query.executeStep())
            {
                return query.getColumn(0);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get panel key log page", "total", "failure", e.what());
        }
        return 0;
    }

    bool PanelKeyLogDal::insertData(const PanelKeyLogModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO " + _tableName + "(thingId,number,attr) VALUES(:thingId,:number,:attr)";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":thingId", data.thingId);
            query.bind(":number", data.number);
            query.bind(":attr", data.attr);
            query.execTheReturnRowId();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert panel btn record", "thingId " + data.thingId, "failure", e.what());
            return false;
        }
    }
}
