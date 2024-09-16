#ifndef FEAT_DAL_HPP
#define FEAT_DAL_HPP

#include <nlohmann/json.hpp>
#include <set>

#include "BaseDal.hpp"
#include "model/FeatDefModel.hpp"
#include "util/OperationLogger.hpp"


namespace dataAccess
{
    extern const std::string FEAT_DEF_TABLE_NAME;

    class FeatDefDal : public BaseDal<FeatDefModel>
    {
    private:
        inline FeatDefModel dataToObject(SQLite::Statement &query);

        std::unordered_map<std::string, std::string> jsonToMap(const std::string &jsonString);
        std::list<std::unordered_map<std::string, std::string>> jsonToArrayOfMaps(const std::string &jsonString);

    public:
        FeatDefDal() : BaseDal<FeatDefModel>(FEAT_DEF_TABLE_NAME) {}

        explicit FeatDefDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<FeatDefModel>(FEAT_DEF_TABLE_NAME, database) {}

        int createTable();
        bool getDataById(const uint32_t &id, FeatDefModel &feat);
        std::vector<FeatDefModel> getData();
        std::vector<FeatDefModel> getDataByProductId(const uint32_t &productId);
        bool getButton(const uint32_t &productId, FeatDefModel &data);
        std::vector<FeatDefModel> getFeatDataOfScene(std::set<int> prodSet);
        bool insertData(const FeatDefModel &data);
        bool updateData(const FeatDefModel &data);
        bool deleteData(const uint32_t &id);
    };
}

#endif