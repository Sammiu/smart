#ifndef SCENE_TASK_ACTION_HPP
#define SCENE_TASK_ACTION_HPP

#include <string>
#include <vector>

namespace dataAccess
{
    struct SceneTaskAction
    {
        int thingId;
        int delay;
        bool enable;
        std::string ctlAttr;
        std::string execType;
        std::string sceneType;
        std::string command;
        std::string macAddress;
        std::string description;
        std::vector<SceneTaskAction> nestedScene;
    };
}

#endif