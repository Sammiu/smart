#pragma once

using namespace std;

namespace dataAccess
{
    struct SceneActionModel
    {
        int id;
        int sceneId;
        int thingId;
        string thingName;
        string type;
        std::unordered_map<string, string> params;
        bool enable;
        string execMode;
        int delay;
        string description;
        string createDateTime;
    };
}
