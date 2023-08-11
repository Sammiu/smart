#pragma once

#include <vector>
#include "model/KnxModel.h"
#include "lib_sqlite/DataBase.h"

namespace DataAccess
{
    class Knx
    {
    private:
        SQLite::DataBase &_database;

    public:
        explicit Knx(SQLite::DataBase &database) : _database(database) {}

        int createTable();
        vector<KnxModel *> getData(int &deviceId);
        int insertData(KnxModel &data);
        int updateData(KnxModel &data);
        int deleteByDevice(int &deviceId);
        int deleteById(int &id);
    };
}