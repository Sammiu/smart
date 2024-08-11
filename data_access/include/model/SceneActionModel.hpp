#ifndef SCENE_ACTION_MODEL_HPP
#define SCENE_ACTION_MODEL_HPP

namespace dataAccess
{
    struct SceneActionModel
    {
        int id;
        int sceneId;
        int thingId;
        std::string thingName;
        std::string type;
        std::unordered_map<std::string, std::string> params;
        bool enable;
        std::string execMode;
        int delay;
        std::string description;
        std::string createDateTime;
    };
}

#endif