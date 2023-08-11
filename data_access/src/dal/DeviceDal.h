#pragma once

#include "BaseDal.h"
#include "lib_sqlite/SQLiteCpp.h"
#include "model/DeviceModel.h"

using namespace std;

namespace DataAccess
{
    class DeviceDal : public BaseDal<DeviceModel>
    {
    private:
        inline DeviceModel *dataToObject(SQLite::Statement &query);

    public:
        explicit DeviceDal(SQLite::DataBase &database)
            : BaseDal<DeviceModel>("device", database) {}

        int createTable();
        DeviceModel getDeviceById(int &id);
        vector<DeviceModel *> getData();
        int insertData(DeviceModel &data);
        int updateData(DeviceModel &data);
        int deleteData(int &id);
    };
}