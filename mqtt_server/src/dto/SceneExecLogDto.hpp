#ifndef RPC_SCENE_EXEC_LOG_DTO_HPP
#define RPC_SCENE_EXEC_LOG_DTO_HPP

#include <string>
#include <set>
#include <nlohmann/json.hpp>

namespace rpcDto
{
    struct SceneExecLogDto
    {
        int id;
        int thingId;
        std::string name;
        std::string icon;
        std::string type;
        std::string attr;
        bool success;
        std::string dateTime;
    };

    inline void to_json(nlohmann::json &j, const SceneExecLogDto &model)
    {
        j = nlohmann::json{
            {"id", model.id},
            {"thingId", model.thingId},
            {"name", model.name},
            {"icon", model.icon},
            {"type", model.type},
            {"success", model.success},
            {"dateTime", model.dateTime}};
    }
}

#endif