#pragma once

#include "DataBase.h"

namespace SQLite
{
    enum class TransactionBehavior
    {
        DEFERRED,
        IMMEDIATE,
        EXCLUSIVE
    };

    class Transaction
    {
    private:
        bool _commited;
        DataBase &_dataBase;

    public:
        explicit Transaction(DataBase &database);
        explicit Transaction(DataBase &database, TransactionBehavior behavior);

        Transaction(const Transaction &) = delete;
        Transaction operator=(const Transaction &) = delete;

        ~Transaction();

        void commit();
        void rollback();
    };
}
