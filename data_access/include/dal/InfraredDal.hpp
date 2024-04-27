#pragma once

#include "BaseDal.hpp"
#include "model/InfraredModel.hpp"

using namespace std;

namespace dataAccess
{
    const string INFRARED_TABLE_NAME = "inreared";

    class InfraredDal : public BaseDal<InfraredModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, InfraredModel &data);

    public:
        InfraredDal() : BaseDal<InfraredModel>(INFRARED_TABLE_NAME) {}

        explicit InfraredDal(shared_ptr<DataBase> &database)
            : BaseDal<InfraredModel>(INFRARED_TABLE_NAME, database) {}

        int createTable();
        bool checkDataExist(const uint32_t &deviceId, const string &ctlAttr);
        vector<InfraredModel> getData(const uint32_t &deviceId);
        bool batchInsetData(const vector<InfraredModel> &irs);
        bool insertData(const InfraredModel &data);
        bool updateData(const InfraredModel &data);
        bool deleteData(const uint32_t &id);
        bool saveData(const InfraredModel &data);
    };
}