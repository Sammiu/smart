#pragma once

#include <string>
#include <lib_sqlite/DataBase.h>
#include "DalCpp.hpp"

using namespace std;
using namespace SQLite;

namespace dataAccess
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
            DeviceDal(database).createTable();
            FeatDefDal(database).createTable();
            InfraredDal(database).createTable();
            KnxDal(database).createTable();
            ProductDal(database).createTable();
            RFrequencyDal(database).createTable();
            SceneActionDal(database).createTable();
            SceneDal(database).createTable();
            SceneTriggerDal(database).createTable();
            SpaceDal(database).createTable();
            UserDal(database).createTable();
            WirelessDal(database).createTable();
        }
    };
}