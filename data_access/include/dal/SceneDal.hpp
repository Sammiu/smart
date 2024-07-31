#pragma once

#include "BaseDal.hpp"
#include "model/SceneModel.hpp"

using namespace std;

namespace dataAccess
{
    const string SCENE_TABLE_NAME = "scene";

    class SceneDal : public BaseDal<SceneModel>
    {
    private:
        inline void dataToObject(SQLite::Statement &query, SceneModel &data);

    public:
        SceneDal() : BaseDal<SceneModel>(SCENE_TABLE_NAME) {}

        explicit SceneDal(shared_ptr<DataBase> &database)
            : BaseDal<SceneModel>(SCENE_TABLE_NAME, database) {}

        int createTable();
        vector<SceneModel> getData();
        vector<SceneModel> getDataWithNotInclude(const int &id);
        bool getDataById(const int &sceneId, SceneModel &scene);
        bool updateStatus(const int &sceneId, bool enable);
        bool insertData(const SceneModel &data);
        bool updateData(const SceneModel &data);
        bool deleteData(const uint32_t &id);
        bool saveData(const SceneModel &data);
    };
}