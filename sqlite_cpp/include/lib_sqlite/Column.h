#pragma once

#include <sqlite3.h>
#include <string>
#include "Exception.h"
#include "Statement.h"

namespace SQLite
{
    class Column
    {
    private:
        TStatementPtr _stmtPtr;
        int _index;

    public:
        explicit Column(const TStatementPtr &stmtPtr, int index);

        const char *getName() const noexcept;

        bool getBool() const noexcept;
        int32_t getInt() const noexcept;
        uint32_t getUInt() const noexcept;
        int64_t getInt64() const noexcept;
        double getDouble() const noexcept;

        const char *getText(const char *defValue = "") const noexcept;
        const void *getBlod() const noexcept;
        std::string getString() const noexcept;
        int getType() const noexcept;

        bool isInteger() const noexcept
        {
            return SQLITE_INTEGER == getType();
        }

        bool isFloat() const noexcept
        {
            return SQLITE_FLOAT == getType();
        }

        bool isText() const noexcept
        {
            return SQLITE_TEXT == getType();
        }

        bool isBlod() const noexcept
        {
            return SQLITE_BLOB == getType();
        }

        bool isNull() const noexcept
        {
            return SQLITE_NULL == getType();
        }

        int getBytes() const noexcept;

        int size() const noexcept
        {
            return getBytes();
        }

        operator char() const
        {
            return static_cast<char>(getInt());
        }

        operator int8_t() const
        {
            return static_cast<int8_t>(getInt());
        }

        operator uint8_t() const
        {
            return static_cast<uint8_t>(getInt());
        }

        operator int16_t() const
        {
            return static_cast<int16_t>(getInt());
        }

        operator uint16_t() const
        {
            return static_cast<uint16_t>(getInt());
        }

        operator int32_t() const
        {
            return getInt();
        }

        operator uint32_t() const
        {
            return getInt();
        }

        operator int64_t() const
        {
            return getInt64();
        }

        operator double() const
        {
            return getDouble();
        }

        operator const char *() const
        {
            return getText();
        }

        operator const void *() const
        {
            return getBlod();
        }

        operator std::string() const
        {
            return getString();
        }
    };
}
