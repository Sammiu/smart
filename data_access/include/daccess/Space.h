#pragma once

#include <memory>
#include <vector>
#include "model/SpaceModel.h"
#include "lib_sqlite/DataBase.h"

using namespace std;

namespace DataAccess
{
    using Spaces = vector<SpaceModel *>;

    class Space
    {
    private:
        SQLite::DataBase &_database;

    public:
        explicit Space(SQLite::DataBase &database) : _database(database){};

        struct Deleter
        {
            void operator()(Spaces *sces_ptr);
        };

        int createTable();
        shared_ptr<Spaces> getData();
        int insertData(SpaceModel &data);
        int updateData(SpaceModel &data);
        int deleteData(int &&id);
    };
}