#pragma once

#include <vector>
#include "model/DeviceModel.h"
#include "lib_sqlite/DataBase.h"

using namespace std;

namespace DataAccess
{
    class Device
    {
    private:
        SQLite::DataBase &_database;

    public:
        explicit Device(SQLite::DataBase &database) : _database(database){};
        int createTable();
        DeviceModel getDeviceById(int &id);
        vector<DeviceModel *> getData();
        int insertData(DeviceModel &data);
        int updateData(DeviceModel &data);
        int deleteData(int &id);
    };
}