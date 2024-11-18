#ifndef SCENE_EXEC_RECORD_MODEL_HPP
#define SCENE_EXEC_RECORD_MODEL_HPP

#include <string>

namespace dataAccess {

    struct SceneExecRecordModel
    {
        int id;
        int thingId;
        std::string name;
        std::string type;
        std::string icon;
        std::string attr;
        bool success;
        std::string dateTime;
    };
}

#endif