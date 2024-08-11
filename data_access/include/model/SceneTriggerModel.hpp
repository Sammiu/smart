#ifndef SCENE_TRIGGER_MODEL_HPP
#define SCENE_TRIGGER_MODEL_HPP

namespace dataAccess
{
    struct SceneTriggerModel
    {
        int id;
        int sceneId;
        int thingId;
        std::string thingName;
        std::string type;
        std::unordered_map<std::string, std::string> params;
        std::string event;
        std::string execMode;
        std::string description;
        std::string createDateTime;
    };
}

#endif
