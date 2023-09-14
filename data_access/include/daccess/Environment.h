#pragma once

#include <string>
#include <memory>
#include <lib_sqlite/DataBase.h>
#include "Category.h"
#include "Device.h"
#include "Knx.h"
#include "Space.h"
#include "User.h"

using namespace std;
using namespace SQLite;

namespace DataAccess
{
    namespace Base
    {
        static const string DATABASE_NAME = "smart.db";

        class Environment
        {
        public:
            Environment(){};
            virtual ~Environment(){};

            static shared_ptr<DataBase> createDataBaseIns()
            {
                return make_shared<DataBase>(DATABASE_NAME);
            }

            static void initDataTable()
            {
                DataBase databse(DATABASE_NAME);
                Category(databse).createTable();
                Device(databse).createTable();
                Knx(databse).createTable();
                Space(databse).createTable();
                User(databse).createTable();
            }
        };
    }
}