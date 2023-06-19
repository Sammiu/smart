#pragma once

#include <sqlite3.h>
#include <string>
#include "Column.h"
#include "Exception.h"

namespace SQLite
{
    class DataBase
    {
    public:
        explicit DataBase(const char *dataBaseName, const char *dataBasePath);
        explicit DataBase(const std::string &dataBaseName, const std::string &dataBasePath) : DataBase(dataBaseName.c_str(),
                                                                                                       dataBasePath.c_str()){};
        ~DataBase(){};

        struct Deleter
        {
            void operator()(sqlite3 *pSqlite);
        };

        DataBase(const DataBase &) = delete;
        DataBase &operator=(const DataBase &) = delete;

        DataBase(DataBase &&database) = default;
        DataBase &operator=(DataBase &&database) = default;

        int exec(const char *queries);
        int exec(const std::string &queries)
        {
            return exec(queries.c_str());
        }

        int tryExec(const char *queries) noexcept;
        int tryExec(const std::string &queries)
        {
            return tryExec(queries.c_str());
        }

        Column execForGet(const char *query);
        Column execForGet(const std::string &query)
        {
            return execForGet(query.c_str());
        }

        bool tableExists(const char *tableName);
        bool tableExists(const std::string &tableName)
        {
            return tableExists(tableName.c_str());
        }

        int64_t getLastInsertRowId() const noexcept;
        int getChanges() const noexcept;
        int getTotalChanges() const noexcept;
        int getErrorCode() const noexcept;
        int getExtendErrorCode() const noexcept;

        const std::string getDatabaseName() const noexcept
        {
            return _sqliteDataBaseName;
        }

        sqlite3 *getHandle() const noexcept
        {
            return _sqlitePtr.get();
        }

        void check(const int ret) const
        {
            if (SQLITE_OK != ret)
            {
                throw SQLite::Exception(getHandle(), ret);
            }
        }

    private:
        std::string _sqliteDataBaseName;
        std::string _sqliteDataBasePath;
        std::unique_ptr<sqlite3, Deleter> _sqlitePtr;
    };
}
