#ifndef SMART_DEV_HANDLER_HPP
#define SMART_DEV_HANDLER_HPP

#include "TopicHandler.hpp"
#include "dal/DeviceDal.hpp"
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

            auto queryHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartDevHandler::getSmartDevData, this, std::placeholders::_1));
            handlers.emplace_back("request/math/device/list", queryHandler);

            auto devCtlHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SmartDevHandler::deviceCtl, this, std::placeholders::_1));
            handlers.emplace_back("request/math/device/ctl", devCtlHandler);

            return handlers;
        }

        std::string getSmartDevData(const std::string &payload)
        {
            try
            {
                auto devs = dataAccess::DeviceDal().getData();
                return toJSONString(ActionResult<std::vector<dataAccess::DeviceModel>>(devs));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc get device", "all", "failure", e.what());
                return toJSONString(ActionResult<std::vector<dataAccess::DeviceModel>>(e.what()));
            }
        }

        std::string deviceCtl(const std::string &payload)
        {
            return "";
        }
    };
}

#endif