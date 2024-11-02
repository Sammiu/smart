#ifndef SMART_DEV_HANDLER_HPP
#define SMART_DEV_HANDLER_HPP

#include "Constants.hpp"
#include "TopicHandler.hpp"
#include "dto/DeviceDto.hpp"
#include "dto/CtlParamsDto.hpp"
#include "logic/DeviceLogic.hpp"
#include "response/ActionResult.hpp"
#include "util/OperationLogger.hpp"

namespace rpc
{
    class SmartDevHandler : public TopicHandler
    {
    public:
        SmartDevHandler() {}
        ~SmartDevHandler() {};

        std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> getHandlerMessages()
        {
            std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> handlers;

            auto queryHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartDevHandler::getDeviceData, this, std::placeholders::_1));
            handlers.emplace_back("request/math/device/list", queryHandler);

            auto controlHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartDevHandler::deviceControl, this, std::placeholders::_1));
            handlers.emplace_back("request/math/device/execute", controlHandler);

            // auto toggleHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SceneHandler::toggleStatus, this, std::placeholders::_1));
            // handlers.emplace_back("request/math/scene/toggle", toggleHandler);

            return handlers;
        }

        std::string getDeviceData(const std::string &payload)
        {
            try
            {
                auto devices = logic::DeviceLogic().getDevices();
                return toJSONString(ActionResult<std::vector<rpcDto::DeviceDto>>(devices));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc get device", "all", "failure", e.what());
                return toJSONString(ActionResult<std::vector<rpcDto::DeviceDto>>(e.what()));
            }
        }

        std::string deviceControl(const std::string &payload)
        {
            try
            {
                auto requestParams = nlohmann::json::parse(payload);
                auto ctlparams = rpcDto::CtlParamsDto::fromJson(requestParams);
                auto ctrlKey = generateCtlKey(ctlparams);
                bool result = logic::DeviceLogic().control(ctlparams.devId, ctrlKey);
                return toJSONString(ActionResult<bool>(result));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc execute scene", "all", "failure", e.what());
                return toJSONString(ActionResult<bool>(e.what()));
            }
        }

        std::string generateCtlKey(rpcDto::CtlParamsDto &ctlParams)
        {
            if (ctlParams.categoryKey == smart::global::SMART_AIR_CONDITIONER)
            {
                std::string power = ctlParams.props["switch"];
                if (power == "0")
                {
                    return "0";
                }
                else
                {
                    auto temperature = ctlParams.props["temperature"];
                    auto mode = ctlParams.props["mode"];
                    auto fanSpeed = ctlParams.props["fanSpeed"];
                    return power.append("-").append(temperature).append("-").append(mode).append("-").append(fanSpeed);
                }
            }
            else if (ctlParams.props.empty())
            {
                return "";
            }

            auto it = ctlParams.props.begin();
            return it->first + "_" + it->second;
        }

        // std::string toggleStatus(const std::string &payload)
        // {
        //     try
        //     {
        //         nlohmann::json requestParams = nlohmann::json::parse(payload);
        //         int sceneId = requestParams["sceneId"].get<int>();
        //         bool status = requestParams["status"].get<bool>();
        //         bool result = logic::SceneLogic().toggle(sceneId, status);
        //         return toJSONString(ActionResult<bool>(result));
        //     }
        //     catch (const std::exception &e)
        //     {
        //         common::OperationLogger::logSystemError("rpc toggle scene", "all", "failure", e.what());
        //         return toJSONString(ActionResult<bool>(e.what()));
        //     }
        // }
    };
}

#endif