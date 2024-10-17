#ifndef SCENE_DAL_HPP
#define SCENE_DAL_HPP

#include "BaseDal.hpp"
#include "model/SceneModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string SCENE_TABLE_NAME;

    class SceneDal : public BaseDal<SceneModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, SceneModel &data);

    public:
        SceneDal() : BaseDal<SceneModel>(SCENE_TABLE_NAME) {}

        explicit SceneDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<SceneModel>(SCENE_TABLE_NAME, database) {}

        int createTable();
        std::vector<SceneModel> getData();
        std::vector<SceneModel> getDataWithNotInclude(const int &id);
        bool getDataById(const int &sceneId, SceneModel &scene);
        bool getStatus(const int &sceneId);
        bool updateStatus(const int &sceneId, bool enable);
        bool insertData(const SceneModel &data);
        bool updateData(const SceneModel &data);
        bool deleteData(const uint32_t &id);
        bool saveData(const SceneModel &data);
        bool updateLastExecTime(const uint32_t &sceneId);
    };
}

#endif