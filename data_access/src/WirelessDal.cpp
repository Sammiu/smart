#include "dal/WirelessDal.h"

namespace DataAccess
{
    int WirelessDal::createTable()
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
        return _database_ptr->exec(sql);
    }

    void WirelessDal::getData(vector<WirelessModel *> &ws)
    {
        string sql = "select * from " + _tableName;
        Statement query(getHandle(), sql);
        while (query.executeStep())
        {
            WirelessModel *wl_ptr = new WirelessModel();
            wl_ptr->id = query.getColumn(0);
            wl_ptr->deviceId = query.getColumn(1);
            wl_ptr->service = query.getColumn(2).getString();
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
        string sql = "INSERT INTO" + _tableName;
        sql.append("(deviceId,service,attr,attrVal,cmdKey,cmd)");
        sql.append("values(:deviceId,:service,:attr,:attrVal,:cmdKey,:cmd)");
        Statement query(getHandle(), sql);
        query.bind(":deviceId", data.deviceId);
        query.bind(":service", data.service);
        query.bind(":attr", data.attr);
        query.bind(":attrVal", data.attrVal);
        query.bind(":cmdKey", data.cmdKey);
        query.bind(":cmd", data.cmd);
        return query.exec();
    }

    int WirelessDal::updateData(const WirelessModel &data)
    {
        string sql = "UPDATE " + _tableName;
        sql.append(" set service=:service, attr=:attr, attrVal=:attrVal, cmdKey=:cmdKey, cmd=:cmd");
        sql.append(" where id=:id");
        Statement query(getHandle(), sql);
        query.bind(":id", data.id);
        query.bind(":service", data.service);
        query.bind(":attr", data.attr);
        query.bind(":attrVal", data.attrVal);
        query.bind(":cmdKey", data.cmdKey);
        query.bind(":cmd", data.cmd);
        return query.exec();
    }

    int WirelessDal::deleteData(const int &id)
    {
        string sql = "DELETE " + _tableName;
        sql.append(" where id=:id");
        Statement query(getHandle(), sql);
        query.bind(":id", id);
        return query.exec();
    }
}