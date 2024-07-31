#pragma once

#include <nlohmann/json.hpp>
#include "BaseDal.hpp"
#include "model/SceneActionModel.hpp"

using namespace std;

namespace dataAccess
{
    const string SCENE_ACTION_TABLE_NAME = "scene_action";

    class SceneActionDal : public BaseDal<SceneActionModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, SceneActionModel &data);
        inline std::unordered_map<std::string, std::string> jsonToMap(const std::string &jsonString);

    public:
        SceneActionDal() : BaseDal<SceneActionModel>(SCENE_ACTION_TABLE_NAME) {}

        explicit SceneActionDal(shared_ptr<DataBase> &database)
            : BaseDal<SceneActionModel>(SCENE_ACTION_TABLE_NAME, database) {}

        int createTable();
        vector<SceneActionModel> getData(const uint32_t &sceneId);
        bool batchInsetData(const vector<SceneActionModel> &actions);
        bool insertData(const SceneActionModel &data);
        bool updateData(const SceneActionModel &data);
        bool deleteBySceneId(const uint32_t &sceneId);
    };
}