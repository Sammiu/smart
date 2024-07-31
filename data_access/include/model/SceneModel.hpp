#pragma once

#include <vector>
#include "SceneActionModel.hpp"
#include "SceneTriggerModel.hpp"

using namespace std;

namespace dataAccess
{
    struct SceneModel
    {
        int id;
        int spaceId;
        string spaceName;
        string name;
        bool enable;
        vector<SceneActionModel> actions;
        vector<SceneTriggerModel> triggers;
        string description;
        string createDateTime;
    };
}
