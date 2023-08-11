#include <string>
#include "KnxDal.h"

using namespace std;

namespace DataAccess
{
    inline KnxModel *KnxDal::dataToObject(SQLite::Statement &query)
    {
        KnxModel *knx_ptr = new KnxModel();
        knx_ptr->id = query.getColumn(0);
        knx_ptr->deviceId = query.getColumn(1);
        knx_ptr->macAddress = query.getColumn(2);
        knx_ptr->controlAddress = query.getColumn(3).getString();
        knx_ptr->statusAddress = query.getColumn(4).getString();
        knx_ptr->createTime = query.getColumn(5).getString();
        return knx_ptr;
    }
    int KnxDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[deviceId] INTEGER CONSTRAINT[foreign_key] REFERENCES[device]([id]),"
                   "[macAddress] INTEGER,"
                   "[controlAddress] varcHAR(15),"
                   "[statusAddress] VARCHAR(15),"
                   "[createTime] DATETIME DEFAULT(datetime()));");
        return _database.exec(sql);
    }

    vector<KnxModel *> KnxDal::getData(int &deviceId)
    {
        vector<KnxModel *> knxs;
        string sql = "select * from " + _tableName + " where deviceId=:deviceId";
        Statement query(_database, sql);
        query.bind(":deviceId", deviceId);
        while (query.executeStep())
        {
            KnxModel *k_ptr = dataToObject(query);
            knxs.push_back(k_ptr);
        }
        return knxs;
    }

    int KnxDal::insertData(KnxModel &data)
    {
        string sql = "insert into " + _tableName;
        sql.append("(deviceId,macAddress,controlAddress,statusAddress)");
        sql.append("values(:deviceId,:macAddress,:controlAddress,:statusAddress)");
        SQLite::Statement query(_database, sql);
        query.bind(":deviceId", data.deviceId);
        query.bind(":macAddress", data.macAddress);
        query.bind(":controlAddress", data.controlAddress);
        query.bind(":statusAddress", data.statusAddress);
        return query.exec();
    }

    int KnxDal::updateData(KnxModel &data)
    {
        string sql = "update " + _tableName;
        sql.append("set macAddress=:macAddress, controlAddress=:controlAddress, statusAddress=:statusAddress");
        sql.append(" where id=:id");
        SQLite::Statement query(_database, sql);
        query.bind(":id", data.id);
        query.bind(":macAddress", data.macAddress);
        query.bind(":controlAddress", data.controlAddress);
        query.bind(":statusAddress", data.statusAddress);
        return query.exec();
    }

    int KnxDal::deleteByDevice(int &deviceId)
    {
        string sql = "delete from " + _tableName + " where deviceId=:deviceId";
        SQLite::Statement query(_database, sql);
        query.bind(":deviceId", deviceId);
        return query.exec();
    }

    int KnxDal::deleteById(int &id)
    {
        string sql = "delete from " + _tableName + " where id=:id";
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}