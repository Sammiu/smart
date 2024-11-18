#include "dal/DeviceDal.hpp"

namespace dataAccess
{
    const std::string DEVICE_TABLE_NAME = "device";

    inline void DeviceDal::dataToObject(SQLite::Statement &query, DeviceModel &data)
    {
        data.id = query.getColumn(0);
        data.productId = query.getColumn(1);
        data.spaceId = query.getColumn(2);
        data.name = query.getColumn(4).getString();
        data.enName = query.getColumn(5).getString();
        data.mac = query.getColumn(6).getString();
        data.protocol = query.getColumn(7);
        data.serialNumber = query.getColumn(8).getString();
        data.description = query.getColumn(9).getString();
        data.createDateTime = query.getColumn(10).getString();
        data.spaceName = query.getColumn(11).getString();
        data.productName = query.getColumn(12).getString();
        data.categoryKey = query.getColumn(13).getString();
    }

    int DeviceDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[productId] INTEGER,"
                       "[spaceId] INTEGER,"
                       "[remoteId] VARCHAR(50),"
                       "[name] VARCHAR(50) NOT NULL,"
                       "[enName] VARCHAR(50),"
                       "[mac] varcHAR(50),"
                       "[protocol] INTEGER,"
                       "[serialNumber] INTEGER,"
                       "[description] VARCHAR(100),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create device table", "database", "failure", e.what());
        }

        return SQLite::NOT_OK;
    }

    bool DeviceDal::getDeviceById(const uint32_t &id, DeviceModel &data)
    {
        try
        {
            std::string sql = "select " + _tableName + ".*, category.key as categoryKey  from " + _tableName;
            sql.append(" LEFT JOIN product ON " + _tableName + ".productId = product.id");
            sql.append(" LEFT JOIN category ON category.id = product.categoryId");
            sql.append(" where " + _tableName + ".id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            while (query.executeStep())
            {
                data.id = query.getColumn(0);
                data.productId = query.getColumn(1);
                data.spaceId = query.getColumn(2);
                data.name = query.getColumn(4).getString();
                data.enName = query.getColumn(5).getString();
                data.mac = query.getColumn(6).getString();
                data.protocol = query.getColumn(7);
                data.serialNumber = query.getColumn(8).getString();
                data.description = query.getColumn(9).getString();
                data.createDateTime = query.getColumn(10).getString();
                data.categoryKey = query.getColumn(11).getString();
                return true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get device", "deviceId " + id, "failure", e.what());
        }
        return false;
    }

    std::vector<DeviceModel> DeviceDal::getData()
    {
        std::vector<DeviceModel> devs;
        try
        {
            std::string sql = "select " + _tableName + ".*, space.name as spaceName, product.name as productName, category.key as categoryKey   from " + _tableName;
            sql.append(" LEFT JOIN space ON " + _tableName + ".spaceId = space.id");
            sql.append(" LEFT JOIN product ON " + _tableName + ".productId = product.id");
            sql.append(" LEFT JOIN category ON category.id = product.categoryId");
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                DeviceModel data;
                dataToObject(query, data);
                devs.push_back(std::move(data));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get device", "all", "failure", e.what());
        }

        return devs;
    }

    std::vector<DeviceModel> DeviceDal::getDataByProtocol(const uint32_t &protocol)
    {
        std::vector<DeviceModel> devs;
        try
        {
            std::string sql = "select " + _tableName + ".*, space.name as spaceName, product.name as productName, category.key as categoryKey from " + _tableName;
            sql.append(" LEFT JOIN space ON " + _tableName + ".spaceId = space.id ");
            sql.append(" LEFT JOIN product ON " + _tableName + ".productId = product.id");
            sql.append(" LEFT JOIN category ON category.id = product.categoryId");
            sql.append(" where " + _tableName + ".protocol = :protocol");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":protocol", protocol);
            while (query.executeStep())
            {
                DeviceModel data;
                dataToObject(query, data);
                devs.push_back(std::move(data));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get device", "protocol " + protocol, "failure", e.what());
        }

        return devs;
    }

    std::vector<SmartDeviceModel> DeviceDal::getSmartDeviceOfScene()
    {
        std::vector<SmartDeviceModel> devs;
        try
        {
            std::string sql = "select " + _tableName + ".id," + _tableName + ".name";
            sql.append(",category.id,category.key,category.name,product.id,product.name from " + _tableName);
            sql.append(" LEFT JOIN product ON " + _tableName + ".productId = product.id");
            sql.append(" LEFT JOIN category ON category.id = product.categoryId");
            SQLite::Statement quey(getHandle(), sql);
            while (quey.executeStep())
            {
                SmartDeviceModel smDev;
                smDev.devId = quey.getColumn(0);
                smDev.devName = quey.getColumn(1).getString();
                smDev.categoryId = quey.getColumn(2);
                smDev.categoryKey = quey.getColumn(3).getString();
                smDev.categoryName = quey.getColumn(4).getString();
                smDev.productId = quey.getColumn(5);
                smDev.productName = quey.getColumn(6).getString();
                devs.push_back(std::move(smDev));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get device of scene", "all", "failure", e.what());
        }
        return devs;
    }

    int DeviceDal::getDeviceCount(const uint32_t &productId)
    {
        try
        {
            std::string sql = "select count(id) as count from " + _tableName + " where productId=:productId";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":productId", productId);
            while (query.executeStep())
            {
                return query.getColumn("count");
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get device count", "productId " + productId, "failure", e.what());
        }
        return 0;
    }

    bool DeviceDal::insertData(const DeviceModel &data)
    {
        try
        {
            std::string sql = "insert into " + _tableName;
            sql.append("(productId,spaceId,name,mac,protocol,serialNumber,description)");
            sql.append("values(:productId,:spaceId,:name,:mac,:protocol,:serialNumber,:description)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":productId", data.productId);
            query.bind(":spaceId", data.spaceId);
            query.bind(":name", data.name);
            query.bind(":mac", data.mac);
            query.bind(":protocol", data.protocol);
            query.bind(":serialNumber", data.serialNumber);
            query.bind(":description", data.description);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert device", "name " + data.name, "failure", e.what());
        }
        return false;
    }

    bool DeviceDal::updateData(const DeviceModel &data)
    {
        try
        {
            std::string sql = "update " + _tableName;
            sql.append(" set productId=:productId,spaceId=:spaceId,name=:name,mac=:mac,");
            sql.append("protocol=:protocol,serialNumber=:serialNumber,description=:description ");
            sql.append("where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":productId", data.productId);
            query.bind(":spaceId", data.spaceId);
            query.bind(":name", data.name);
            query.bind(":mac", data.mac);
            query.bind(":protocol", data.protocol);
            query.bind(":serialNumber", data.serialNumber);
            query.bind(":description", data.description);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update device", "deviceId " + data.id, "failure", e.what());
        }
        return false;
    }

    bool DeviceDal::deleteData(const uint32_t &id)
    {
        try
        {
            std::string sql = "delete from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete device", "deviceId " + id, "failure", e.what());
        }
        return false;
    }
}