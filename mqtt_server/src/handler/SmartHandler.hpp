#ifndef SMART_DEV_HANDLER_HPP
#define SMART_DEV_HANDLER_HPP

#include "Constants.hpp"
#include "TopicHandler.hpp"
#include "dto/DeviceDto.hpp"
#include "dto/CtlParamsDto.hpp"
#include "logic/SmartLogic.hpp"
#include "response/ActionResult.hpp"
#include "util/OperationLogger.hpp"

namespace rpc
{
    class SmartHandler : public TopicHandler
    {
    public:
        SmartHandler() {}
        ~SmartHandler() {};

        std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> getHandlerMessages()
        {
            std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> handlers;

            auto queryHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartHandler::getDeviceData, this, std::placeholders::_1));
            handlers.emplace_back("request/math/device/list", queryHandler);

            auto controlHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartHandler::deviceControl, this, std::placeholders::_1));
            handlers.emplace_back("request/math/device/execute", controlHandler);

            auto keyLogHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartHandler::getPanelLatestKeyLog, this, std::placeholders::_1));
            handlers.emplace_back("request/math/panel/latest/log", keyLogHandler);

            auto keyLogPaginationHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartHandler::getPanelKeyLogPagination, this, std::placeholders::_1));
            handlers.emplace_back("request/math/panel/pagination/log", keyLogPaginationHandler);

            return handlers;
        }

        std::string getDeviceData(const std::string &payload)
        {
            try
            {
                auto devices = logic::SmartLogic().getDevices();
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
                bool result = logic::SmartLogic().control(ctlparams.devId, ctrlKey);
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

        std::string getPanelLatestKeyLog(const std::string &payload)
        {
            try
            {
                int deviceId = std::stoi(payload);
                auto logs = logic::SmartLogic().getPanelLatestKeyLog(deviceId);
                return toJSONString(ActionResult<std::vector<rpcDto::KeyLogDto>>(logs));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("get panel key log", "latest", "failure", e.what());
                return toJSONString(ActionResult<std::string>(e.what()));
            }
        }

        std::string getPanelKeyLogPagination(const std::string &payload)
        {
            try
            {
                int lastId = 0;
                std::string limitDate;
                nlohmann::json requestParams = nlohmann::json::parse(payload);
                auto deviceId = requestParams["deviceId"].get<int>();
                auto pageSize = requestParams["pageSize"].get<int>();
                if (requestParams.contains("lastId"))
                {
                    lastId = requestParams["lastId"].get<int>();
                }
                if (requestParams.contains("limitDate"))
                {
                    limitDate = requestParams["limitDate"].get<std::string>();
                }

                auto pageData = logic::SmartLogic().getPanelKeyLogPagination(deviceId, pageSize, lastId, limitDate);
                return toJSONString(ActionResult<rpcDto::PageDataDto<rpcDto::KeyLogDto>>(pageData));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc get panel key log", "pagination", "failure", e.what());
                return toJSONString(ActionResult<std::string>(e.what()));
            }
        }
    };
}

#endif