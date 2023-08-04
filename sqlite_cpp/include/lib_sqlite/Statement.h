#pragma once

#include <map>
#include <memory>
#include <sqlite3.h>
#include <string>
#include "Exception.h"

namespace SQLite
{
    using TStatementPtr = std::shared_ptr<sqlite3_stmt>;

    class DataBase;
    class Column;

    class Statement
    {

    private:
        std::string _query;
        sqlite3 *_sqlite;
        TStatementPtr _preparedStatement;
        int _columnCount;
        int _hasRow;
        int _done;

        mutable std::map<std::string, int> mColumnNames;

        void check(const int ret) const
        {
            if (SQLITE_OK != ret)
            {
                throw SQLite::Exception(_sqlite, ret);
            }
        }

        void checkRow() const
        {
            if (false == _hasRow)
            {
                throw SQLite::Exception("No row to get a column from. executeStep() was not called, or returned false.");
            }
        }

        void checkIndex(const int aIndex) const
        {
            if ((aIndex < 0) || (aIndex >= _columnCount))
            {
                throw SQLite::Exception("Column index out of range.");
            }
        }

        void checkTheExecutionIsDone(const int &ret)
        {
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
        }

        TStatementPtr prepareStatement();
        sqlite3_stmt *getPreparedStatement() const;

    public:
        Statement(const DataBase &database, const char *query);
        Statement(const DataBase &database, std::string &query) : Statement(database, query.c_str())
        {
        }

        ~Statement(){};

        Statement(const Statement &) = delete;
        Statement operator=(const Statement &) = delete;

        Statement(Statement &&aStatement) noexcept;
        Statement &operator=(Statement &&aStatement) = default;

        void reset();
        int tryReset() noexcept;
        void clearBindings();
        int getIndex(const char *name) const;

        void bind(const int index, const int32_t value);
        void bind(const int index, const uint32_t value);
        void bind(const int index, const int64_t value);
        void bind(const int index, const double value);
        void bind(const int index, const char *value);
        void bind(const int index, const std::string &value);
        void bind(const int index, const void *value, const int size);
        void bindNoCopy(const int index, const char *value);
        void bindNoCopy(const int index, const std::string &value);
        void bindNoCopy(const int index, const void *value, const int size);
        void bind(const int index);

        void bind(const char *name, const int32_t value)
        {
            bind(getIndex(name), value);
        }

        void bind(const char *name, const uint32_t value)
        {
            bind(getIndex(name), value);
        }

        void bind(const char *name, const int64_t value)
        {
            bind(getIndex(name), value);
        }

        void bind(const char *name, const double value)
        {
            bind(getIndex(name), value);
        }

        void bind(const char *name, const char *value)
        {
            bind(getIndex(name), value);
        }

        void bind(const char *name, const std::string &value)
        {
            bind(getIndex(name), value);
        }

        void bind(const char *name, const void *value, const int size)
        {
            bind(getIndex(name), value, size);
        }

        void bindCopy(const char *name, const char *value)
        {
            bindNoCopy(getIndex(name), value);
        }

        void bindCopy(const char *name, const std::string &value)
        {
            bindNoCopy(getIndex(name), value);
        }

        void bindCopy(const char *name, const void *value, const int size)
        {
            bindNoCopy(getIndex(name), value, size);
        }

        void bind(const char *name)
        {
            bind(getIndex(name));
        }

        void bind(const std::string &name, const int32_t value)
        {
            bind(name.c_str(), value);
        }

        void bind(const std::string &name, const uint32_t value)
        {
            bind(name.c_str(), value);
        }

        void bind(const std::string &name, const int64_t value)
        {
            bind(name.c_str(), value);
        }

        void bind(const std::string &name, const double value)
        {
            bind(name.c_str(), value);
        }

        void bind(const std::string &name, const char *value)
        {
            bind(name.c_str(), value);
        }

        void bind(const std::string &name, const std::string &value)
        {
            bind(name.c_str(), value);
        }

        void bind(const std::string &name, const void *value, const int size)
        {
            bind(name.c_str(), value, size);
        }

        void bindCopy(const std::string &name, const char *value)
        {
            bindCopy(name.c_str(), value);
        }

        void bindCopy(const std::string &name, const std::string &value)
        {
            bindCopy(name.c_str(), value);
        }

        void bindCopy(const std::string &name, const void *value, const int size)
        {
            bindCopy(name.c_str(), value, size);
        }

        void bind(const std::string &name)
        {
            bind(name.c_str());
        }

        bool executeStep();
        int exec();
        int execTheReturnRowId();
        int tryExecuteStep() noexcept;
        Column getColumn(const int index) const;
        Column getColumn(const char *name) const;
        int getColumnIndex(const char *apName) const;
        const char *getColumnDeclaredType(const int aIndex) const;
        int getChanges() const noexcept;
        const std::string &getQuery() const
        {
            return _query;
        }

        std::string getExpandedSQL() const;

        int getColumnCount() const
        {
            return _columnCount;
        }

        bool hasRow() const
        {
            return _hasRow;
        }

        bool isDone() const
        {
            return _done;
        }

        int getBindParameterCount() const noexcept;
        int getErrorCode() const noexcept;
        int getExtendedErrorCode() const noexcept;
        const char *getErrorMsg() const noexcept;
    };
}