#pragma once

#include <memory>
#include <vector>
#include "model/SpaceModel.h"
#include "lib_sqlite/DataBase.h"

using namespace std;

namespace DataAccess
{
    class Space
    {
    private:
        SQLite::DataBase &_database;

    public:
        explicit Space(SQLite::DataBase &database) : _database(database){};
        int createTable();
        vector<shared_ptr<SpaceModel>> getData();
        int insertData(SpaceModel &data);
        int updateData(SpaceModel &data);
        int deleteData(int &&id);
    };
}