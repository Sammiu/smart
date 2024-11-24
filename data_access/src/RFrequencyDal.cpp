#include "dal/RFrequencyDal.hpp"

namespace dataAccess
{
    const std::string RF_FREQUENCY_TABLE_NAME = "radio_frequency";

    int RFrequencyDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[deviceId] INTEGER,"
                       "[attr] VARCHAR(50),"
                       "[name] VARCHAR(50),"
                       "[value] VARCHAR(50),"
                       "[command] VARCHAR(60),"
                       "[desc] VARCHAR(80),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create radio_frequency table", "database", "failure", e.what());
        }

        return SQLite::NOT_OK;
    }

    std::vector<RFrequencyModel> RFrequencyDal::getConfigByDeviceId(const uint32_t &deviceId)
    {
        std::vector<RFrequencyModel> irs;
        try
        {
            std::string sql = "select * from " + _tableName + " where deviceId=:deviceId";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", deviceId);
            while (query.executeStep())
            {
                RFrequencyModel data;
                data.id = query.getColumn(0);
                data.deviceId = query.getColumn(1);
                data.attr = query.getColumn(2).getString();
                data.name = query.getColumn(3).getString();
                data.value = query.getColumn(4).getString();
                data.command = query.getColumn(5).getString();
                data.desc = query.getColumn(6).getString();
                data.createTime = query.getColumn(7).getString();
                irs.push_back(std::move(data));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get radio_frequency", "deviceId " + deviceId, "failure", e.what());
        }

        return irs;
    }

    bool RFrequencyDal::getConfigByCommand(const std::string &command, RFrequencyModel &rfrequency)
    {
        try
        {
            std::string sql = "select * from " + _tableName + " where command=:command";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":command", command);
            while (query.executeStep())
            {
                RFrequencyModel data;
                rfrequency.id = query.getColumn(0);
                rfrequency.deviceId = query.getColumn(1);
                rfrequency.attr = query.getColumn(2).getString();
                rfrequency.name = query.getColumn(3).getString();
                rfrequency.value = query.getColumn(4).getString();
                rfrequency.command = query.getColumn(5).getString();
                return true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get radio_frequency config of command", "command", "failure", e.what());
        }
        return false;
    }

    bool RFrequencyDal::insertData(const RFrequencyModel &data)
    {
        try
        {
            std::string sql = "insert into " + _tableName;
            sql.append("(deviceId,attr,name,value,command,desc)");
            sql.append("values(:deviceId,:attr,:name,:value,:command,:desc)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", data.deviceId);
            query.bind(":attr", data.attr);
            query.bind(":name", data.name);
            query.bind(":value", data.value);
            query.bind(":command", data.command);
            query.bind(":desc", data.desc);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert radio_frequency", "name " + data.name, "failure", e.what());
        }
        return false;
    }

    bool RFrequencyDal::updateData(const RFrequencyModel &data)
    {
        try
        {
            std::string sql = "update " + _tableName;
            sql.append(" set attr=:attr,name=:name, value=:value, command=:command, desc=:desc");
            sql.append("where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":attr", data.attr);
            query.bind(":name", data.name);
            query.bind(":value", data.value);
            query.bind(":command", data.command);
            query.bind(":desc", data.desc);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update radio_frequency", "id " + data.id, "failure", e.what());
        }
        return false;
    }

    bool RFrequencyDal::deleteData(const uint32_t &deviceId)
    {
        try
        {
            std::string sql = "delete from " + _tableName + " where deviceId=:deviceId";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", deviceId);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete radio_frequency", "deviceId " + deviceId, "failure", e.what());
        }
        return false;
    }

    bool RFrequencyDal::saveData(const std::vector<RFrequencyModel> &data)
    {
        SQLite::Transaction trans(getDatabase());
        try
        {
            for (auto &item : data)
            {
                if (item.id > 0)
                    updateData(item);
                else
                    insertData(item);
            }
            trans.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            trans.rollback();
            common::OperationLogger::logSystemError("save radio_frequency", "size " + data.size(), "failure", e.what());
        }
        return false;
    }
}