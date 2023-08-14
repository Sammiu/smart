#pragma once

#include <vector>
#include "model/DeviceModel.h"
#include "lib_sqlite/DataBase.h"

using namespace std;

namespace DataAccess
{
    using Devices = vector<DeviceModel *>;
    class Device
    {
    private:
        SQLite::DataBase &_database;

    public:
        explicit Device(SQLite::DataBase &database) : _database(database){};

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