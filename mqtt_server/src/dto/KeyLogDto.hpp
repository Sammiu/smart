#ifndef RPC_KEY_LOG_DTO_HPP
#define RPC_KEY_LOG_DTO_HPP

#include <string>
#include <nlohmann/json.hpp>
#include <unordered_map>

namespace rpcDto
{
    struct KeyLogDto
    {
        int id;
        int thingId;
        std::string number;
        std::string attr;
        std::string dateTime;
    };

    inline void to_json(nlohmann::json &j, const KeyLogDto &model)
    {
        j = nlohmann::json{
            {"id", model.id},
            {"thingId", model.thingId},
            {"number", model.number},
            {"attr", model.attr},
            {"dateTime", model.dateTime}};
    }
}

#endif