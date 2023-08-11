#include "DeviceDal.h"

namespace DataAccess
{
    inline DeviceModel *DeviceDal::dataToObject(SQLite::Statement &query)
    {
        DeviceModel *dev_ptr = new DeviceModel();
        dev_ptr->id = query.getColumn(0);
        dev_ptr->categoryId = query.getColumn(1);
        dev_ptr->spaceId = query.getColumn(2);
        dev_ptr->name = query.getColumn(3).getString();
        dev_ptr->mac = query.getColumn(4).getString();
        dev_ptr->protocol = query.getColumn(5);
        dev_ptr->serialNumber = query.getColumn(6);
        dev_ptr->desc = query.getColumn(7).getString();
        dev_ptr->sort = query.getColumn(8);
        dev_ptr->createDateTime = query.getColumn(9).getString();
        return dev_ptr;
    }

    int DeviceDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[categoryId] INTEGER,"
                   "[spaceId] INTEGER,"
                   "[name] VARCHAR(50) NOT NULL,"
                   "[mac] varcHAR(50),"
                   "[protocol] INTEGER,"
                   "[serialNumber] INTEGER,"
                   "[desc] VARCHAR(100),"
                   "[sort] INTEGER,"
                   "[createDateTime] DATETIME DEFAULT (datetime()));");
        return _database.exec(sql);
    }

    DeviceModel DeviceDal::getDeviceById(int &id)
    {
        string sql = "select * from " + _tableName + " where id=:id";
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        while (query.executeStep())
        {
            DeviceModel item;
            item.id = query.getColumn(0);
            item.categoryId = query.getColumn(1);
            item.spaceId = query.getColumn(2);
            item.name = query.getColumn(3).getString();
            item.mac = query.getColumn(4).getString();
            item.protocol = query.getColumn(5);
            item.serialNumber = query.getColumn(6);
            item.desc = query.getColumn(7).getString();
            item.sort = query.getColumn(8);
            item.createDateTime = query.getColumn(9).getString();
            return item;
        }

        throw std::runtime_error("there was exception, not found device data");
    }

    vector<DeviceModel *> DeviceDal::getData()
    {
        string sql = "select * from " + _tableName;
        SQLite::Statement query(_database, sql);
        vector<DeviceModel *> devices;
        while (query.executeStep())
        {
            DeviceModel *dev_ptr = dataToObject(query);
            devices.push_back(dev_ptr);
        }
        return devices;
    }

    int DeviceDal::insertData(DeviceModel &data)
    {
        string sql = "insert into " + _tableName;
        sql.append("(categoryId,spaceId,name,mac,protocol,serialNumber,desc,sort)");
        sql.append("values(:categoryId,:spaceId,:name,:mac,:protocol,:serialNumber,:desc,:sort)");
        sql.append(" where id=:id");
        SQLite::Statement query(_database, sql);
        query.bind(":id", data.id);
        query.bind(":categoryId", data.categoryId);
        query.bind(":spaceId", data.spaceId);
        query.bind(":name", data.name);
        query.bind(":mac", data.mac);
        query.bind(":protocol", data.protocol);
        query.bind(":serialNumber", data.serialNumber);
        query.bind(":desc", data.desc);
        query.bind(":sort", data.sort);
        return query.exec();
    }

    int DeviceDal::updateData(DeviceModel &data)
    {
        string sql = "update " + _tableName;
        sql.append("set categoryId=:categoryId,spaceId=:spaceId,name=:name,mac=:mac,");
        sql.append("protocol=:protocol,serialNumber=:serialNumber,desc=:desc,sort=:sort ");
        sql.append("where id=:id");
        SQLite::Statement query(_database, sql);
        query.bind(":id", data.id);
        query.bind(":categoryId", data.categoryId);
        query.bind(":spaceId", data.spaceId);
        query.bind(":name", data.name);
        query.bind(":mac", data.mac);
        query.bind(":protocol", data.protocol);
        query.bind(":serialNumber", data.serialNumber);
        query.bind(":desc", data.desc);
        query.bind(":sort", data.sort);
        return query.exec();
    }

    int DeviceDal::deleteData(int &id)
    {
        string sql = "delete from " + _tableName + " where id=:id";
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}