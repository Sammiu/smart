#pragma once

#include <string>
#include <lib_sqlite/DataBase.h>
#include "DalCpp.h"

using namespace std;
using namespace SQLite;

namespace DataAccess
{
    class Environment
    {
    public:
        Environment(){};
        virtual ~Environment(){};

        static void initDataTable()
        {
            shared_ptr<DataBase> database = make_shared<DataBase>(DATABASE_NAME);
            CategoryDal(database).createTable();
            CategoryAttrDal(database).createTable();
            CategoryServiceDal(database).createTable();
            DeviceDal(database).createTable();
            KnxDal(database).createTable();
            SpaceDal(database).createTable();
            UserDal(database).createTable();
            WirelessDal(database).createTable();
        }
    };
}