#include <sqlite3.h>
#include "lib_sqlite/DataBase.h"
#include "lib_sqlite/Exception.h"
#include "lib_sqlite/Transaction.h"

namespace SQLite
{
    Transaction::Transaction(DataBase &database, TransactionBehavior behavoir)
        : _commited(false), _dataBase(database)
    {
        const char *stmt;
        switch (behavoir)
        {
        case TransactionBehavior::DEFERRED:
            stmt = "BEGIN DEFERRED";
            break;
        case TransactionBehavior::IMMEDIATE:
            stmt = "BEGIN IMMEDIATE";
            break;
        case TransactionBehavior::EXCLUSIVE:
            stmt = "BEGIN EXCLUSIVE";
            break;
        default:
            throw Exception("invalid/unkonw transaction behavoir", SQLITE_ERROR);
            break;
        }
        _dataBase.exec(stmt);
    }

    Transaction::Transaction(DataBase &database) : _commited(false), _dataBase(database)
    {
        _dataBase.exec("BEGIN TRANSACTION");
    }

    Transaction::~Transaction()
    {
        if (false == _commited)
        {
            try
            {
                _dataBase.exec("ROLLBACK TRANSACTION");
            }
            catch (const std::exception &e)
            {
            }
        }
    }

    void Transaction::commit()
    {
        if (_commited)
        {
            throw Exception("Transaction already commited.");
        }
        else
        {
            _dataBase.exec("COMMIT TRANSACTION");
            _commited = true;
        }
    }

    void Transaction::rollback()
    {
        if (_commited)
        {
            throw Exception("Transaction already commited.");
        }
        else
        {
            _dataBase.exec("ROLLBACK TRANSACTION");
        }
    }
}