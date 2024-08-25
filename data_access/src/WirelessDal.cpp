#include "dal/WirelessDal.hpp"

namespace dataAccess
{
    int WirelessDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[deviceId] INTEGER,"
                       "[service] varchAR(50),"
                       "[attr] varchAR(50),"
                       "[attrVal] INTEGER,"
                       "[cmdKey] varchAR(100),"
                       "[cmd] varchAR(1000),"
                       "[createDateTime] DATETIME DEFAULT (datetime()));");
            _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }

        return SQLite::OK;
    }

    void WirelessDal::getData(std::vector<WirelessModel *> &ws)
    {
        std::string sql = "select * from " + _tableName;
        SQLite::Statement query(getHandle(), sql);
        while (query.executeStep())
        {
            WirelessModel *wl_ptr = new WirelessModel();
            wl_ptr->id = query.getColumn(0);
            wl_ptr->deviceId = query.getColumn(1);
            wl_ptr->attr = query.getColumn(3).getString();
            wl_ptr->attrVal = query.getColumn(4);
            wl_ptr->cmdKey = query.getColumn(5).getString();
            wl_ptr->cmd = query.getColumn(6).getString();
            wl_ptr->createTime = query.getColumn(7).getString();
            ws.push_back(wl_ptr);
        }
    }

    int WirelessDal::insertData(const WirelessModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO" + _tableName;
            sql.append("(deviceId,service,attr,attrVal,cmdKey,cmd)");
            sql.append("values(:deviceId,:service,:attr,:attrVal,:cmdKey,:cmd)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", data.deviceId);
            query.bind(":attr", data.attr);
            query.bind(":attrVal", data.attrVal);
            query.bind(":cmdKey", data.cmdKey);
            query.bind(":cmd", data.cmd);
            query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }

    int WirelessDal::updateData(const WirelessModel &data)
    {
        try
        {
            std::string sql = "UPDATE " + _tableName;
            sql.append(" set service=:service, attr=:attr, attrVal=:attrVal, cmdKey=:cmdKey, cmd=:cmd");
            sql.append(" where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":attr", data.attr);
            query.bind(":attrVal", data.attrVal);
            query.bind(":cmdKey", data.cmdKey);
            query.bind(":cmd", data.cmd);
            query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }

    int WirelessDal::deleteData(const int &id)
    {
        try
        {
            std::string sql = "DELETE " + _tableName;
            sql.append(" where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }
}