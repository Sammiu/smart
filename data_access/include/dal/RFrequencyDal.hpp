#ifndef RFREQUNCY_DAL_HPP
#define RFREQUNCY_DAL_HPP

#include "BaseDal.hpp"
#include "model/RFrequencyModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string RF_FREQUENCY_TABLE_NAME;

    class RFrequencyDal : public BaseDal<RFrequencyModel>
    {
    private:
    public:
        RFrequencyDal() : BaseDal<RFrequencyModel>(RF_FREQUENCY_TABLE_NAME) {}

        explicit RFrequencyDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<RFrequencyModel>(RF_FREQUENCY_TABLE_NAME, database) {}

        int createTable();
        std::vector<RFrequencyModel> getConfigByDeviceId(const uint32_t &deviceId);
        bool getConfigByCommand(const std::string &command, RFrequencyModel &rfrequency);
        bool insertData(const RFrequencyModel &data);
        bool updateData(const RFrequencyModel &data);
        bool deleteData(const uint32_t &deviceId);
        bool saveData(const std::vector<RFrequencyModel> &data);
    };
}

#endif