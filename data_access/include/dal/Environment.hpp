#ifndef ENV_DAL_HPP
#define ENV_DAL_HPP

#include <lib_sqlite/DataBase.h>
#include "DalCpp.hpp"

namespace dataAccess
{
    class Environment
    {
    public:
        Environment() {};
        virtual ~Environment() {};

        static void initDataTable()
        {
            std::shared_ptr<SQLite::DataBase> database = std::make_shared<SQLite::DataBase>(DATABASE_NAME);
            CategoryDal(database).createTable();
            DeviceDal(database).createTable();
            FeatDefDal(database).createTable();
            InfraredDal(database).createTable();
            LoggerDal(database).createTable();
            ProductDal(database).createTable();
            PanelKeyLogDal(database).createTable();
            RFrequencyDal(database).createTable();
            SceneActionDal(database).createTable();
            SceneDal(database).createTable();
            SceneExecRecordDal(database).createTable();
            SceneTriggerDal(database).createTable();
            SpaceDal(database).createTable();
            UserDal(database).createTable();
        }
    };
}

#endif