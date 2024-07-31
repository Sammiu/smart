#pragma once

#include "BaseDal.hpp"
#include "model/DeviceModel.hpp"
#include "model/SmartDeviceModel.hpp"

using namespace std;

namespace dataAccess
{
    class DeviceDal : public BaseDal<DeviceModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, DeviceModel &data);

    public:
        DeviceDal() : BaseDal<DeviceModel>("device") {}

        explicit DeviceDal(shared_ptr<DataBase> &database)
            : BaseDal<DeviceModel>("device", database) {}

        int createTable();
        bool getDeviceById(const uint32_t &id, DeviceModel &data);
        vector<DeviceModel> getData();
        vector<DeviceModel> getDataByProtocol(const uint32_t &protocol);
        vector<SmartDeviceModel> getSmartDeviceOfScene();
        int getDeviceCount(const uint32_t &productId);
        bool insertData(const DeviceModel &data);
        bool updateData(const DeviceModel &data);
        bool deleteData(const uint32_t &id);
    };
}