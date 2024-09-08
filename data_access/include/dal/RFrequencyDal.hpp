#ifndef RFREQUNCY_DAL_HPP
#define RFREQUNCY_DAL_HPP

#include "BaseDal.hpp"
#include "model/RFrequencyModel.hpp"

namespace dataAccess
{
    const std::string TABLE_NAME = "radio_frequency";

    class RFrequencyDal : public BaseDal<RFrequencyModel>
    {
    private:
    public:
        RFrequencyDal() : BaseDal<RFrequencyModel>(TABLE_NAME) {}

        explicit RFrequencyDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<RFrequencyModel>(TABLE_NAME, database) {}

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