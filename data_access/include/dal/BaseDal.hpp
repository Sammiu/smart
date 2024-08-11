#ifndef BASE_DAL_HPP
#define BASE_DAL_HPP


#include <iostream>
#include <vector>
#include <unordered_map>
#include "lib_sqlite/SQLiteCpp.h"

namespace dataAccess
{
    static const std::string DATABASE_NAME = "smart.db";

    template <typename T>
    class BaseDal
    {
    protected:
        std::string _tableName;
        std::shared_ptr<SQLite::DataBase> _database_ptr;

    public:
        BaseDal(std::string tableName)
            : _tableName(tableName), _database_ptr(std::make_shared<SQLite::DataBase>(DATABASE_NAME)) {}

        BaseDal(std::string tableName, std::shared_ptr<SQLite::DataBase> &database)
            : _tableName(tableName), _database_ptr(database)
        {
        }

        SQLite::DataBase *getHandle() const noexcept
        {
            return _database_ptr.get();
        }

        SQLite::DataBase &getDatabase() const noexcept
        {
            return *_database_ptr.get();
        }

        virtual ~BaseDal() {}

        virtual int createTable() = 0;
    };
}

#endif