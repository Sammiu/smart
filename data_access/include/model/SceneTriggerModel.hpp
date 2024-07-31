#pragma once

#include <string>

using namespace std;

namespace dataAccess
{
    struct SceneTriggerModel
    {
        int id;
        int sceneId;
        int thingId;
        string thingName;
        string type;
        std::unordered_map<string, string> params;
        string event;
        string execMode;
        string description;
        string createDateTime;
    };
}
