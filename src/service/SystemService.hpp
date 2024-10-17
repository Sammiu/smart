#ifndef SYSTEM_SERVICE_HPP
#define SYSTEM_SERVICE_HPP

#include "ResponseDto.hpp"
#include "dal/DalCpp.hpp"

class SystemService
{
public:
    SystemService() {};
    virtual ~SystemService() {};

    oatpp::Object<ResponseDto<oatpp::Boolean>> recoveryFactorySetting()
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::Boolean>>::createShared();
        auto database = std::make_shared<SQLite::DataBase>(dataAccess::DATABASE_NAME);
        SQLite::Transaction transaction(*database.get());
        try
        {
            dataAccess::CategoryDal(database).resetTable();
            dataAccess::DeviceDal(database).resetTable();
            dataAccess::FeatDefDal(database).resetTable();
            dataAccess::InfraredDal(database).resetTable();
            dataAccess::LoggerDal(database).resetTable();
            dataAccess::ProductDal(database).resetTable();
            dataAccess::RFrequencyDal(database).resetTable();
            dataAccess::SceneDal(database).resetTable();
            dataAccess::SceneExecRecordDal(database).resetTable();
            dataAccess::SceneActionDal(database).resetTable();
            dataAccess::SceneTriggerDal(database).resetTable();
            dataAccess::SpaceDal(database).resetTable();
            // dataAccess::UserDal(database).resetTable();

            transaction.commit();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("recoveryFactorySetting", "", "failure", e.what());
            transaction.rollback();
        }
        return resDto;
    }
};

#endif