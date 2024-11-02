#ifndef RPC_TOPIC_HANDLE_HPP
#define RPC_TOPIC_HANDLE_HPP

#include <functional>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <unordered_map>
#include <vector>

#include "response/ActionResult.hpp"

namespace rpc
{
    using HandlerMessage = std::function<std::string(const std::string &payload)>;

    class TopicHandler
    {
    public:
        virtual std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> getHandlerMessages() = 0;

        template <typename T>
        std::string toJSONString(ActionResult<T> &result)
        {
            nlohmann::json jsonData = result;
            return jsonData.dump();
        }

        template <typename T>
        std::string toJSONString(ActionResult<T> &&result)
        {
            nlohmann::json jsonData = result;
            return jsonData.dump();
        }

        std::unordered_map<std::string, std::string> jsonToMap(nlohmann::json jsonObject)
        {
            std::unordered_map<std::string, std::string> resultMap;
            for (auto &item : jsonObject.items())
            {
                resultMap[item.key()] = item.value();
            }
            return resultMap;
        }
    };
}

#endif