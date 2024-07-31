#include <sqlite3.h>
#include "lib_sqlite/Column.h"
#include "lib_sqlite/Statement.h"

namespace SQLite
{
    Column::Column(const TStatementPtr &stmtPtr, int index) : _stmtPtr(stmtPtr), _index(index)
    {

        if (!stmtPtr)
        {
            throw SQLite::Exception("Statement was destoryed");
        }
    }

    const char *Column::getName() const noexcept
    {
        return sqlite3_column_name(_stmtPtr.get(), _index);
    }

    bool Column::getBool() const noexcept
    {
        int colVal = sqlite3_column_int(_stmtPtr.get(), _index);
        return (colVal != 0);
    }

    int32_t Column::getInt() const noexcept
    {
        return sqlite3_column_int(_stmtPtr.get(), _index);
    }

    uint32_t Column::getUInt() const noexcept
    {
        return static_cast<uint32_t>(getInt64());
    }

    int64_t Column::getInt64() const noexcept
    {
        return sqlite3_column_int64(_stmtPtr.get(), _index);
    }

    double Column::getDouble() const noexcept
    {
        return sqlite3_column_double(_stmtPtr.get(), _index);
    }

    const char *Column::getText(const char *defValue /* = "" */) const noexcept
    {
        auto text = reinterpret_cast<const char *>(sqlite3_column_text(_stmtPtr.get(), _index));
        return text ? text : defValue;
    }

    const void *Column::getBlod() const noexcept
    {
        return sqlite3_column_blob(_stmtPtr.get(), _index);
    }

    std::string Column::getString() const noexcept
    {
        (void)sqlite3_column_bytes(_stmtPtr.get(), _index);
        auto data = static_cast<const char *>(sqlite3_column_blob(_stmtPtr.get(), _index));
        return std::string(data, sqlite3_column_bytes(_stmtPtr.get(), _index));
    }

    int Column::getType() const noexcept
    {
        return sqlite3_column_type(_stmtPtr.get(), _index);
    }

    int Column::getBytes() const noexcept
    {
        return sqlite3_column_bytes(_stmtPtr.get(), _index);
    }
}