#include "dal/DeviceDal.hpp"

namespace dataAccess
{
    inline DeviceModel DeviceDal::dataToObject(SQLite::Statement &query)
    {
        DeviceModel data;
        data.id = query.getColumn(0);
        data.categoryId = query.getColumn(1);
        data.spaceId = query.getColumn(3);
        data.name = query.getColumn(4).getString();
        data.mac = query.getColumn(5).getString();
        data.protocol = query.getColumn(6);
        data.serialNumber = query.getColumn(7).getString();
        data.description = query.getColumn(8).getString();
        data.sort = query.getColumn(9);
        data.createDateTime = query.getColumn(10).getString();
        data.sName = query.getColumn(11).getString();
        data.cName = query.getColumn(12).getString();
        return data;
    }

    int DeviceDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[categoryId] INTEGER,"
                       "[spaceId] INTEGER,"
                       "[remoteId] VARCHAR(50) NULL,"
                       "[name] VARCHAR(50) NOT NULL,"
                       "[mac] varcHAR(50),"
                       "[protocol] INTEGER,"
                       "[serialNumber] INTEGER,"
                       "[description] VARCHAR(100),"
                       "[sort] INTEGER,"
                       "[createDateTime] DATETIME DEFAULT (datetime()));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }

        return NOT_OK;
    }

    bool DeviceDal::getDeviceById(const uint32_t &id, DeviceModel &data)
    {
        try
        {
            string sql = "select * from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            while (query.executeStep())
            {
                data.id = query.getColumn(0);
                data.categoryId = query.getColumn(1);
                data.spaceId = query.getColumn(3);
                data.name = query.getColumn(4).getString();
                data.mac = query.getColumn(5).getString();
                data.protocol = query.getColumn(6);
                data.serialNumber = query.getColumn(7).getString();
                data.description = query.getColumn(8).getString();
                data.sort = query.getColumn(9);
                data.createDateTime = query.getColumn(10).getString();
                return true;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        throw std::runtime_error("there was exception, not found device data");
    }

    vector<DeviceModel> DeviceDal::getData()
    {
        vector<DeviceModel> devs;
        try
        {
            string sql = "select " + _tableName + ".*, space.name as sName, category.name as cName  from " + _tableName;
            sql.append(" LEFT JOIN space ON " + _tableName + ".spaceId = space.id");
            sql.append(" LEFT JOIN category ON " + _tableName + ".categoryId = category.id");
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                DeviceModel data = dataToObject(query);
                devs.push_back(std::move(data));
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }

        return devs;
    }

    bool DeviceDal::insertData(const DeviceModel &data)
    {
        try
        {
            string sql = "insert into " + _tableName;
            sql.append("(categoryId,spaceId,remoteId,name,mac,protocol,serialNumber,description,sort)");
            sql.append("values(:categoryId,:remoteId,:spaceId,:name,:mac,:protocol,:serialNumber,:description,:sort)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":categoryId", data.categoryId);
            query.bind(":spaceId", data.spaceId);
            query.bind(":remoteId", data.remoteId);
            query.bind(":name", data.name);
            query.bind(":mac", data.mac);
            query.bind(":protocol", data.protocol);
            query.bind(":serialNumber", data.serialNumber);
            query.bind(":description", data.description);
            query.bind(":sort", data.sort);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }

    bool DeviceDal::updateData(const DeviceModel &data)
    {
        try
        {
            string sql = "update " + _tableName;
            sql.append("set categoryId=:categoryId,spaceId=:spaceId,remoteId=:remoteId,name=:name,mac=:mac,");
            sql.append("protocol=:protocol,serialNumber=:serialNumber,description=:description,sort=:sort ");
            sql.append("where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":categoryId", data.categoryId);
            query.bind(":spaceId", data.spaceId);
            query.bind(":remoteId", data.remoteId);
            query.bind(":name", data.name);
            query.bind(":mac", data.mac);
            query.bind(":protocol", data.protocol);
            query.bind(":serialNumber", data.serialNumber);
            query.bind(":description", data.description);
            query.bind(":sort", data.sort);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }

    bool DeviceDal::deleteData(const uint32_t &id)
    {
        try
        {
            string sql = "delete from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }
}