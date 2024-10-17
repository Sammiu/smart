#ifndef RPC_SCENE_DTO_HPP
#define RPC_SCENE_DTO_HPP

#include <string>
#include <set>
#include <nlohmann/json.hpp>

namespace rpcDto
{
    struct SceneDto
    {
        int id;
        std::string name;
        bool enable;
        int sort;
        std::set<std::string> triggers;
        std::string icon;
        std::string lastExecutionTime;
        std::string createTime;
    };

    inline void to_json(nlohmann::json &j, const SceneDto &model)
    {
        j = nlohmann::json{
            {"id", model.id},
            {"name", model.name},
            {"enable", model.enable},
            {"sort", model.sort},
            {"icon", model.icon},
            {"triggers", model.triggers},
            {"lastExecutionTime", model.lastExecutionTime},
            {"createTime", model.createTime}};
    }
}

#endif