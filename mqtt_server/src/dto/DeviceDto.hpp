#ifndef RPC_DEVICE_DTO_HPP
#define RPC_DEVICE_DTO_HPP

#include <string>
#include <set>
#include <nlohmann/json.hpp>
#include <unordered_map>

namespace rpcDto
{
    struct DeviceDto
    {
        int id;
        int productId;
        int spaceId;
        int categoryId;
        std::string categoryKey;
        std::string sName;
        std::string name;
        int protocol;
        std::unordered_map<std::string, std::unordered_map<std::string, std::string>> specs;
        std::string mac;
        std::string createTime;
    };

    inline void to_json(nlohmann::json &j, const DeviceDto &model)
    {
        j = nlohmann::json{
            {"id", model.id},
            {"productId", model.productId},
            {"spaceId", model.spaceId},
            {"categoryId", model.categoryId},
            {"categoryKey", model.categoryKey},
            {"sName", model.sName},
            {"name", model.name},
            {"protocol", model.protocol},
            {"mac", model.mac},
            {"specs", model.specs},
            {"createTime", model.createTime}};
    }
}

#endif