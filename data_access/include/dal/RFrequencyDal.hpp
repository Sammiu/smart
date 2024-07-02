#pragma once

#include "BaseDal.hpp"
#include "model/RFrequencyModel.hpp"

using namespace std;

namespace dataAccess
{
    const string TABLE_NAME = "radio_frequency";

    class RFrequencyDal : public BaseDal<RFrequencyModel>
    {
    private:

    public:
        RFrequencyDal() : BaseDal<RFrequencyModel>(TABLE_NAME) {}

        explicit RFrequencyDal(shared_ptr<DataBase> &database)
            : BaseDal<RFrequencyModel>(TABLE_NAME, database) {}

        int createTable();
        vector<RFrequencyModel> getConfigByDeviceId(const uint32_t &deviceId);
        bool insertData(const RFrequencyModel &data);
        bool updateData(const RFrequencyModel &data);
        bool deleteData(const uint32_t &deviceId);
        bool saveData(const vector<RFrequencyModel> &data);
    };
}