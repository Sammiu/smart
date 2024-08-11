#ifndef SCENE_TRIGGER_DAL_HPP
#define SCENE_TRIGGER_DAL_HPP

#include <nlohmann/json.hpp>
#include "BaseDal.hpp"
#include "model/SceneTriggerModel.hpp"

namespace dataAccess
{
    const std::string SCENE_TRIGGER_TABLE_NAME = "scene_trigger";

    class SceneTriggerDal : public BaseDal<SceneTriggerModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, SceneTriggerModel &data);
        inline std::unordered_map<std::string, std::string> jsonToMap(const std::string &jsonString);

    public:
        SceneTriggerDal() : BaseDal<SceneTriggerModel>(SCENE_TRIGGER_TABLE_NAME) {}

        explicit SceneTriggerDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<SceneTriggerModel>(SCENE_TRIGGER_TABLE_NAME, database) {}

        int createTable();
        std::vector<SceneTriggerModel> getData(const uint32_t &sceneId);
        bool batchInsetData(const std::vector<SceneTriggerModel> &triggers);
        bool insertData(const SceneTriggerModel &data);
        bool updateData(const SceneTriggerModel &data);
        bool deleteBySceneId(const uint32_t &sceneId);
    };
}

#endif