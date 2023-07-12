#include <sqlite3.h>
#include <string>
#include "lib_sqlite/Column.h"
#include "lib_sqlite/DataBase.h"
#include "lib_sqlite/Exception.h"
#include "lib_sqlite/Statement.h"

namespace SQLite
{
    Statement::Statement(const DataBase &__database, const char *query)
        : _query(query),
          _sqlite(__database.getHandle()),
          _preparedStatement(prepareStatement())
    {
        _columnCount = sqlite3_column_count(_preparedStatement.get());
    }

    Statement::Statement(Statement &&aStatement) noexcept
        : _query(std::move(aStatement._query)),
          _sqlite(aStatement._sqlite),
          _preparedStatement(aStatement._preparedStatement),
          _columnCount(aStatement._columnCount),
          _hasRow(aStatement._hasRow),
          _done(aStatement._done)
    {
        aStatement._sqlite = nullptr;
        aStatement._columnCount = 0;
        aStatement._hasRow = false;
        aStatement._done = false;
    }

    void Statement::reset()
    {
        const int ret = tryReset();
        check(ret);
    }

    int Statement::tryReset() noexcept
    {
        _hasRow = false;
        _done = false;
        return sqlite3_reset(_preparedStatement.get());
    }

    void Statement::clearBindings()
    {
        const int ret = sqlite3_clear_bindings(getPreparedStatement());
        check(ret);
    }

    int Statement::getIndex(const char *name) const
    {
        return sqlite3_bind_parameter_index(getPreparedStatement(), name);
    }

    void Statement::bind(const int index, const int32_t value)
    {
        const int ret = sqlite3_bind_int64(getPreparedStatement(), index, value);
        check(ret);
    }

    void Statement::bind(const int index, const int64_t value)
    {
        const int ret = sqlite3_bind_int64(getPreparedStatement(), index, value);
        check(ret);
    }

    void Statement::bind(const int index, const double value)
    {
        const int ret = sqlite3_bind_double(getPreparedStatement(), index, value);
        check(ret);
    }

    void Statement::bind(const int index, const std::string &value)
    {
        const int ret = sqlite3_bind_text(getPreparedStatement(), index, value.c_str(),
                                          static_cast<int>(value.size()), SQLITE_TRANSIENT);
        check(ret);
    }

    void Statement::bind(const int index, const char *value)
    {
        const int ret = sqlite3_bind_text(getPreparedStatement(), index, value, -1, SQLITE_TRANSIENT);
        check(ret);
    }

    void Statement::bindNoCopy(const int index, const std::string &value)
    {
        const int ret = sqlite3_bind_text(getPreparedStatement(), index, value.c_str(),
                                          static_cast<int>(value.size()), SQLITE_STATIC);
        check(ret);
    }

    void Statement::bindNoCopy(const int index, const char *value)
    {
        const int ret = sqlite3_bind_text(getPreparedStatement(), index, value, -1, SQLITE_STATIC);
        check(ret);
    }

    void Statement::bindNoCopy(const int index, const void *value, const int size)
    {
        const int ret = sqlite3_bind_blob(getPreparedStatement(), index, value, size, SQLITE_TRANSIENT);
        check(ret);
    }

    void Statement::bind(const int index)
    {
        const int ret = sqlite3_bind_null(getPreparedStatement(), index);
        check(ret);
    }

    bool Statement::executeStep()
    {
        const int ret = tryExecuteStep();
        if ((SQLITE_ROW != ret) && (SQLITE_DONE != ret)) // on row or no (more) row ready, else it's a problem
        {
            if (ret == sqlite3_errcode(_sqlite))
            {
                throw SQLite::Exception(_sqlite, ret);
            }
            else
            {
                throw SQLite::Exception("Statement needs to be reseted", ret);
            }
        }

        return _hasRow;
    }

    int Statement::exec()
    {
        const int ret = tryExecuteStep();
        if (SQLITE_DONE != ret) // the statement has finished executing successfully
        {
            if (SQLITE_ROW == ret)
            {
                throw SQLite::Exception("exec() does not expect results. Use executeStep.");
            }
            else if (ret == sqlite3_errcode(_sqlite))
            {
                throw SQLite::Exception(_sqlite, ret);
            }
            else
            {
                throw SQLite::Exception("Statement needs to be reseted", ret);
            }
        }

        // Return the number of rows modified by those SQL statements (INSERT, UPDATE or DELETE)
        return sqlite3_changes(_sqlite);
    }

    int Statement::tryExecuteStep() noexcept
    {
        if (_done)
        {
            return SQLITE_MISUSE;
        }

        const int ret = sqlite3_step(_preparedStatement.get());
        if (SQLITE_ROW == ret)
        {
            _hasRow = true;
        }
        else
        {
            _hasRow = false;
            _done = SQLITE_DONE == ret;
        }
        return ret;
    }

    Column Statement::getColumn(const int index) const
    {
        checkRow();
        checkIndex(index);
        return Column(_preparedStatement, index);
    }

    Column Statement::getColumn(const char *name) const
    {
        checkRow();
        const int index = getIndex(name);
        return Column(_preparedStatement, index);
    }

    int Statement::getColumnIndex(const char *apName) const
    {
        if (mColumnNames.empty())
        {
            for (int i = 0; i < _columnCount; ++i)
            {
                const char *pName = sqlite3_column_name(getPreparedStatement(), i);
                mColumnNames[pName] = i;
            }
        }

        const auto iIndex = mColumnNames.find(apName);
        if (iIndex == mColumnNames.end())
        {
            throw SQLite::Exception("Unknown column name.");
        }

        return iIndex->second;
    }

    const char *Statement::getColumnDeclaredType(const int index) const
    {
        checkIndex(index);
        const char *result = sqlite3_column_decltype(getPreparedStatement(), index);
        if (!result)
        {
            throw SQLite::Exception("Could not determine declared column type.");
        }
        else
        {
            return result;
        }
    }

    int Statement::getChanges() const noexcept
    {
        return sqlite3_changes(_sqlite);
    }

    int Statement::getErrorCode() const noexcept
    {
        return sqlite3_errcode(_sqlite);
    }

    int Statement::getExtendedErrorCode() const noexcept
    {
        return sqlite3_extended_errcode(_sqlite);
    }

    const char *Statement::getErrorMsg() const noexcept
    {
        return sqlite3_errmsg(_sqlite);
    }

    TStatementPtr Statement::prepareStatement()
    {
        sqlite3_stmt *statement;
        const int ret = sqlite3_prepare(_sqlite, _query.c_str(), static_cast<int>(_query.size()), &statement, nullptr);
        if (SQLITE_OK != ret)
        {
            throw SQLite::Exception(_sqlite, ret);
        }
        return TStatementPtr(statement, [](sqlite3_stmt *stmt)
                             { sqlite3_finalize(stmt); });
    }

    sqlite3_stmt *Statement::getPreparedStatement() const
    {
        sqlite3_stmt *ret = _preparedStatement.get();
        if (ret)
        {
            return ret;
        }
        throw SQLite::Exception("Statement was not prepared.");
    }
}