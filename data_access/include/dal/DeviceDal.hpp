#ifndef DEVICE_DAL_HPP
#define DEVICE_DAL_HPP

#include "BaseDal.hpp"
#include "model/DeviceModel.hpp"
#include "model/SmartDeviceModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string DEVICE_TABLE_NAME;
    class DeviceDal : public BaseDal<DeviceModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, DeviceModel &data);

    public:
        DeviceDal() : BaseDal<DeviceModel>(DEVICE_TABLE_NAME) {}

        explicit DeviceDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<DeviceModel>(DEVICE_TABLE_NAME, database) {}

        int createTable();
        bool getDeviceById(const uint32_t &id, DeviceModel &data);
        std::vector<DeviceModel> getData();
        std::vector<DeviceModel> getDataByProtocol(const uint32_t &protocol);
        std::vector<SmartDeviceModel> getSmartDeviceOfScene();
        int getDeviceCount(const uint32_t &productId);
        bool insertData(const DeviceModel &data);
        bool updateData(const DeviceModel &data);
        bool deleteData(const uint32_t &id);
    };
}
#endif