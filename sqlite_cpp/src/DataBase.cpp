#include <assert.h>
#include <sqlite3.h>
#include <string>
#include "lib_sqlite/Column.h"
#include "lib_sqlite/DataBase.h"
#include "lib_sqlite/Exception.h"
#include "lib_sqlite/Statement.h"

namespace SQLite
{
    const int OK = SQLITE_OK;
    const int NOT_OK = -1;

    DataBase::DataBase(const char *dataBaseName)
        : _sqliteDataBaseName(dataBaseName)
    {
        sqlite3 *handle;
        int rc = sqlite3_open(dataBaseName, &handle);
        if (rc == SQLITE_OK)
        {
            _sqlitePtr.reset(handle);
        }
        else
        {
            throw Exception(handle, rc);
        }
    }

    void DataBase::Deleter::operator()(sqlite3 *pSqlite)
    {
        const int ret = sqlite3_close(pSqlite);
        (void)ret;

        assert(SQLITE_OK == ret && "database is locked");
    }

    int DataBase::exec(const char *queries)
    {
        const int ret = tryExec(queries);
        check(ret);

        return sqlite3_changes(getHandle());
    }

    int DataBase::tryExec(const char *queries) noexcept
    {
        return sqlite3_exec(getHandle(), queries, nullptr, nullptr, nullptr);
    }

    Column DataBase::execForGet(const char *query)
    {
        Statement sttm(*this, query);
        (void)sttm.executeStep();
        return sttm.getColumn(0);
    }
}