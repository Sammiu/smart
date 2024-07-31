#pragma once

#include <set>
#include "BaseDal.hpp"
#include "model/FeatDefModel.hpp"
#include <nlohmann/json.hpp>

using namespace std;

namespace dataAccess
{
    const string FEAT_DEF_TABLE_NAME = "feature";

    class FeatDefDal : public BaseDal<FeatDefModel>
    {
    private:
        inline FeatDefModel dataToObject(SQLite::Statement &query);

        std::unordered_map<std::string, std::string> jsonToMap(const std::string &jsonString);
        std::list<std::unordered_map<std::string, std::string>> jsonToArrayOfMaps(const std::string &jsonString);

    public:
        FeatDefDal() : BaseDal<FeatDefModel>(FEAT_DEF_TABLE_NAME) {}

        explicit FeatDefDal(shared_ptr<DataBase> &database)
            : BaseDal<FeatDefModel>(FEAT_DEF_TABLE_NAME, database) {}

        int createTable();
        bool getDataById(const uint32_t &id, FeatDefModel &feat);
        vector<FeatDefModel> getData();
        vector<FeatDefModel> getDataByProductId(const uint32_t &productId);
        bool getButton(const uint32_t &productId, FeatDefModel &data);
        vector<FeatDefModel> getFeatDataOfScene(std::set<int> prodSet);
        bool insertData(const FeatDefModel &data);
        bool updateData(const FeatDefModel &data);
        bool deleteData(const uint32_t &id);
    };
}