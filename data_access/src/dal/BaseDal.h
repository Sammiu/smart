#pragma once

#include <string>
#include <memory>
#include <vector>
#include "lib_sqlite/SQLiteCpp.h"

template <typename T>
class BaseDal
{
protected:
    std::string _tableName;
    SQLite::DataBase &_database;

public:
    BaseDal(std::string tableName, SQLite::DataBase &&database)
        : _tableName(tableName), _database(database)
    {
    }

    virtual int createTable() = 0;
    virtual std::shared_ptr<std::vector<T>> getData() = 0;
};
