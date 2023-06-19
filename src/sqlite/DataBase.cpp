#include <assert.h>
#include <sqlite3.h>
#include <string>
#include "Column.h"
#include "DataBase.h"
#include "Exception.h"
#include "Statement.h"

namespace SQLite
{
    DataBase::DataBase(const char *dataBaseName, const char *dataBasePath)
        : _sqliteDataBaseName(dataBaseName),
          _sqliteDataBasePath(dataBasePath)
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