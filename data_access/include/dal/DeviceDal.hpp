#pragma once

#include "BaseDal.hpp"
#include "model/DeviceModel.hpp"

using namespace std;

namespace dataAccess
{
    class DeviceDal : public BaseDal<DeviceModel>
    {
    private:
        inline DeviceModel dataToObject(SQLite::Statement &query);

    public:
       DeviceDal(): BaseDal<DeviceModel>("device") {}

        explicit DeviceDal(shared_ptr<DataBase> &database)
            : BaseDal<DeviceModel>("device", database) {}

        int createTable();
        bool getDeviceById(const uint32_t &id, DeviceModel &data);
        vector<DeviceModel> getData();
        bool insertData(const DeviceModel &data);
        bool updateData(const DeviceModel &data);
        bool deleteData(const uint32_t &id);
    };
}