#ifndef SCENE_ACTION_DAL_HPP
#define SCENE_ACTION_DAL_HPP

#include <nlohmann/json.hpp>

#include "BaseDal.hpp"
#include "Constants.hpp"
#include "model/SceneActionModel.hpp"
#include "model/SceneTaskAction.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string SCENE_ACTION_TABLE_NAME;

    class SceneActionDal : public BaseDal<SceneActionModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, SceneActionModel &data);
        inline std::unordered_map<std::string, std::string> jsonToMap(const std::string &jsonString);

    public:
        SceneActionDal() : BaseDal<SceneActionModel>(SCENE_ACTION_TABLE_NAME) {}

        explicit SceneActionDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<SceneActionModel>(SCENE_ACTION_TABLE_NAME, database) {}

        int createTable();
        std::vector<SceneActionModel> getData(const uint32_t &sceneId);
        bool batchInsetData(const std::vector<SceneActionModel> &actions);
        bool insertData(const SceneActionModel &data);
        bool updateData(const SceneActionModel &data);
        bool deleteBySceneId(const uint32_t &sceneId);

        std::vector<SceneTaskAction> getTaskActions(const uint32_t &sceneId);
    };
}

#endif