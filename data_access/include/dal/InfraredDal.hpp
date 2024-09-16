#ifndef INFRARED_DAL_HPP
#define INFRARED_DAL_HPP

#include "BaseDal.hpp"
#include "model/InfraredModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string INFRARED_TABLE_NAME;

    class InfraredDal : public BaseDal<InfraredModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, InfraredModel &data);

    public:
        InfraredDal() : BaseDal<InfraredModel>(INFRARED_TABLE_NAME) {}

        explicit InfraredDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<InfraredModel>(INFRARED_TABLE_NAME, database) {}

        int createTable();
        bool checkDataExist(const uint32_t &deviceId, const std::string &ctlAttr);
        std::string getCommand(const uint32_t &deviceId, const std::string &ctlAttr);
        std::vector<InfraredModel> getData(const uint32_t &deviceId);
        bool batchInsetData(const std::vector<InfraredModel> &irs);
        bool insertData(const InfraredModel &data);
        bool updateData(const InfraredModel &data);
        bool deleteData(const uint32_t &id);
        bool saveData(const InfraredModel &data);
    };
}

#endif