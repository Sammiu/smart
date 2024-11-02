#ifndef RPC_CTL_PARAMS_DTO_HPP
#define RPC_CTL_PARAMS_DTO_HPP

#include <string>
#include <set>
#include <nlohmann/json.hpp>
#include <unordered_map>

namespace rpcDto
{
    struct CtlParamsDto
    {
        int devId;
        std::string categoryKey;
        std::unordered_map<std::string, std::string> props;

        static CtlParamsDto fromJson(const nlohmann::json &j)
        {
            CtlParamsDto dto;
            dto.devId = j["devId"];
            dto.categoryKey = j["categoryKey"];

            for (auto &item : j["props"].items())
            {
                dto.props[item.key()] = item.value();
            }

            return dto;
        }
    };

    inline void to_json(nlohmann::json &j, const CtlParamsDto &model)
    {
        j = nlohmann::json{
            {"id", model.devId},
            {"categoryKey", model.categoryKey},
            {"props", model.props}};
    }
}

#endif