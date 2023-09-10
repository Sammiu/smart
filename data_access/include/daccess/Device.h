#pragma once

#include <vector>
#include "model/DeviceModel.h"
#include "lib_sqlite/DataBase.h"
#include "../src/dal/DeviceDal.h"

using namespace std;

namespace DataAccess
{
    using Devices = vector<DeviceModel *>;
    
    class Device
    {
    private:
        DeviceDal _dal;

    public:
        explicit Device(SQLite::DataBase &database) : _dal(DeviceDal(database)){};

        struct Deleter
        {
            void operator()(Devices *des_ptr);
        };

        int createTable();
        DeviceModel getDeviceById(int &id);
        shared_ptr<vector<DeviceModel *>> getData();
        int insertData(DeviceModel &data);
        int updateData(DeviceModel &data);
        int deleteData(int &id);
    };
}