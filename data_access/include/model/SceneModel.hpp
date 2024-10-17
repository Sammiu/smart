#ifndef SCENE_MODEL_HPP
#define SCENE_MODEL_HPP

#include "SceneActionModel.hpp"
#include "SceneTriggerModel.hpp"

namespace dataAccess
{
    struct SceneModel
    {
        int id;
        int spaceId;
        std::string spaceName;
        std::string name;
        std::string icon;
        bool enable;
        int sort;
        std::vector<SceneActionModel> actions;
        std::vector<SceneTriggerModel> triggers;
        std::string description;
        std::string lastExecutionTime;
        std::string createDateTime;
    };
}

#endif