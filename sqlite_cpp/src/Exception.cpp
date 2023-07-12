#include <sqlite3.h>
#include <stdexcept>
#include "lib_sqlite/Exception.h"

namespace SQLite
{
    Exception::Exception(const char *errorMessage, int ret)
        : std::runtime_error(errorMessage),
          _errorCode(ret),
          _extendErrorCode(-1)
    {
    }

    Exception::Exception(sqlite3 *sqlite)
        : std::runtime_error(sqlite3_errmsg(sqlite)),
          _errorCode(sqlite3_errcode(sqlite)),
          _extendErrorCode(sqlite3_extended_errcode(sqlite))
    {
    }

    Exception::Exception(sqlite3 *sqlite, int ret)
        : std::runtime_error(sqlite3_errmsg(sqlite)),
          _errorCode(ret),
          _extendErrorCode(sqlite3_extended_errcode(sqlite))
    {
    }

    const char *Exception::getErrorStr() const noexcept
    {
        return sqlite3_errstr(_errorCode);
    }
}