#pragma once

#include <sqlite3.h>
#include <stdexcept>
#include <string>

namespace SQLite
{
    class Exception : public std::runtime_error
    {
    private:
        int _errorCode;
        int _extendErrorCode;

    public:
        Exception(const char *errorMessage, int ret);
        Exception(const std::string &errorMessage, int ret) : Exception(errorMessage.c_str(), ret)
        {
        }
        explicit Exception(const char *errorMessage) : Exception(errorMessage, -1)
        {
        }
        explicit Exception(const std::string &errorMessage) : Exception(errorMessage.c_str(), -1)
        {
        }
        explicit Exception(sqlite3 *sqlite);
        explicit Exception(sqlite3 *sqlite, int ret);

        int getErrorCode() const noexcept
        {
            return _errorCode;
        }

        int getExtendedErrorCode() const noexcept
        {
            return _extendErrorCode;
        }

        const char *getErrorStr() const noexcept;

        ~Exception(){};
    };
}
