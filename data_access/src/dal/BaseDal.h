#pragma once

#include <string>
#include <memory>
#include <vector>
#include "lib_sqlite/SQLiteCpp.h"

using namespace std;

namespace DataAccess
{
    template <typename T>
    class BaseDal
    {
    protected:
        std::string _tableName;
        SQLite::DataBase &_database;

    public:
        BaseDal(std::string tableName, SQLite::DataBase &database)
            : _tableName(tableName), _database(database)
        {
        }

        virtual int createTable() = 0;
        // virtual vector<shared_ptr<T>> getData() = 0;
    };
}
