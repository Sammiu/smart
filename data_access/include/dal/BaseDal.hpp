#pragma once

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "lib_sqlite/SQLiteCpp.h"

using namespace std;
using namespace SQLite;

namespace dataAccess
{
    static const string DATABASE_NAME = "smart.db";

    template <typename T>
    class BaseDal
    {
    protected:
        string _tableName;
        shared_ptr<DataBase> _database_ptr;

    public:
        BaseDal(string tableName)
            : _tableName(tableName), _database_ptr(make_shared<DataBase>(DATABASE_NAME)) {}

        BaseDal(string tableName, shared_ptr<DataBase> &database)
            : _tableName(tableName), _database_ptr(database)
        {
        }

        DataBase *getHandle() const noexcept
        {
            return _database_ptr.get();
        }

        DataBase &getDatabase() const noexcept
        {
            return *_database_ptr.get();
        }

        virtual ~BaseDal() {}

        virtual int createTable() = 0;
    };
}
