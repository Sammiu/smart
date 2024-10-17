#include "dal/LoggerDal.hpp"

namespace dataAccess
{
    const std::string LOG_TABLE_NAME = "operation_log";

    int LoggerDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[category] INTEGER,"
                       "[type] VARCHAR(50),"
                       "[userId] VARCHAR(50),"
                       "[action] VARCHAR(50),"
                       "[target] VARCHAR(50),"
                       "[result] VARCHAR(50),"
                       "[reason] VARCHAR(500),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
        }

        return SQLite::NOT_OK;
    }

    std::vector<LoggerModel> LoggerDal::getLogs(const unsigned int &offset,
                                                const unsigned int &limit,
                                                const unsigned int &category,
                                                const std::string &type)
    {
        std::vector<LoggerModel> logs;
        try
        {
            std::string sql = "select * from " + _tableName;
            std::vector<std::string> conditions;
            if (category < 10000)
                conditions.push_back("category = :category");

            if (!type.empty())
                conditions.push_back("type = :type");

            if (!conditions.empty())
            {
                sql.append(" WHERE ");
                sql.append(join(conditions, " AND "));
            }

            sql.append(" ORDER BY createDateTime desc LIMIT :limit OFFSET :offset");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":limit", limit);
            query.bind(":offset", (offset - 1) * limit);

            if (category < 10000)
                query.bind(":category", category);

            if (!type.empty())
                query.bind(":type", type);

            while (query.executeStep())
            {
                LoggerModel log;
                log.id = query.getColumn(0);
                log.category = query.getColumn(1);
                log.type = query.getColumn(2).getString();
                log.userId = query.getColumn(3).getString();
                log.action = query.getColumn(4).getString();
                log.target = query.getColumn(5).getString();
                log.result = query.getColumn(6).getString();
                log.reason = query.getColumn(7).getString();
                log.createDateTime = query.getColumn(8).getString();
                logs.push_back(log);
            }
        }
        catch (const std::exception &e)
        {
        }
        return logs;
    }

    unsigned int LoggerDal::getTotal(const unsigned int &category, const std::string &type)
    {
        try
        {
            std::string sql = "select count(id) as total from " + _tableName;
            std::vector<std::string> conditions;
            if (category < 10000)
                conditions.push_back("category = :category");

            if (!type.empty())
                conditions.push_back("type = :type");

            if (!conditions.empty())
            {
                sql.append(" WHERE ");
                sql.append(join(conditions, " AND "));
            }

            SQLite::Statement query(getHandle(), sql);
            if (category < 10000)
                query.bind(":category", category);

            if (!type.empty())
                query.bind(":type", type);

            if (query.executeStep())
            {
                return query.getColumn(0);
            }
        }
        catch (const std::exception &e)
        {
        }
        return 0;
    }

    void LoggerDal::insertLog(const LoggerModel &log)
    {
        try
        {
            std::string sql = "insert into " + _tableName;
            sql.append("(category,type,action,target,result,reason) values(:category,:type,:action,:target,:result,:reason)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":category", log.category);
            query.bind(":type", log.type);
            query.bind(":action", log.action);
            query.bind(":target", log.target);
            query.bind(":result", log.result);
            query.bind(":reason", log.reason);
            query.execTheReturnRowId();
        }
        catch (const std::exception &e)
        {
        }
    }

    std::string LoggerDal::join(const std::vector<std::string> &conditions,
                                const std::string &delimiter)
    {
        std::ostringstream oss;
        for (size_t i = 0; i < conditions.size(); ++i)
        {
            if (i > 0)
            {
                oss << delimiter;
            }

            oss << conditions[i];
        }

        return oss.str();
    }
}