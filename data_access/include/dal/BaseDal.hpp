#ifndef BASE_DAL_HPP
#define BASE_DAL_HPP

#include <vector>
#include <unordered_map>
#include "lib_sqlite/SQLiteCpp.h"
#include "Env.hpp"
// #include "util/OperationLogger.hpp"

namespace dataAccess
{
    static const std::string DATABASE_NAME = smart::global::Env::getInstallPath() + "smart.db";

    class LoggerModel;
    class OperationLogger;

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

        int deleteTable()
        {
            try
            {
                std::string sql = "drop table " + _tableName;
                _database_ptr->exec(sql);
                return SQLite::OK;
            }
            catch (const std::exception &e)
            {
                // common::OperationLogger::logSystemError("delete table " + _tableName, "database", "failed", e.what());
                return SQLite::NOT_OK;
            }
        }

        int resetTable()
        {
            try
            {
                std::string deleteSql = "delete from " + _tableName;
                _database_ptr->exec(deleteSql);

                std::string resetSql = "delete from sqlite_sequence where name = '" + _tableName + "';";
                _database_ptr->exec(resetSql);
                return SQLite::OK;
            }
            catch (const std::exception &e)
            {
                // common::OperationLogger::logSystemError("reset table " + _tableName, "database", "", e.what());
                throw std::runtime_error("failed the reset " + _tableName + "  table.");
            }
        }
    };
}

#endif