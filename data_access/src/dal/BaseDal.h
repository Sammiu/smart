#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "lib_sqlite/SQLiteCpp.h"

using namespace std;
using namespace SQLite;

namespace DataAccess
{
    template <typename T>
    class BaseDal
    {
    protected:
        string _tableName;
        DataBase &_database;

    public:
        BaseDal(string tableName, DataBase &database)
            : _tableName(tableName), _database(database)
        {
        }

        virtual int createTable() = 0;
    };
}
