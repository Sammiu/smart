#ifndef SCENE_HANDLER_HPP
#define SCENE_HANDLER_HPP

#include "dal/SceneDal.hpp"
#include "TopicHandler.hpp"
#include "logic/SceneLogic.hpp"
#include "response/ActionResult.hpp"
#include "util/OperationLogger.hpp"

namespace rpc
{
    class SceneHandler : public TopicHandler
    {
    public:
        SceneHandler() {}
        ~SceneHandler() {};

        std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> getHandlerMessages()
        {
            std::vector<std::pair<std::string, std::shared_ptr<HandlerMessage>>> handlers;

            auto queryHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SceneHandler::getSceneData, this, std::placeholders::_1));
            handlers.emplace_back("request/math/scene/list", queryHandler);

            auto queryExecLogHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SceneHandler::getExecuteLogs, this, std::placeholders::_1));
            handlers.emplace_back("request/math/scene/execute/logs", queryExecLogHandler);

            auto executeHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SceneHandler::executeScene, this, std::placeholders::_1));
            handlers.emplace_back("request/math/scene/execute", executeHandler);

            auto toggleHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SceneHandler::toggleStatus, this, std::placeholders::_1));
            handlers.emplace_back("request/math/scene/toggle", toggleHandler);

            return handlers;
        }

        std::string getSceneData(const std::string &payload)
        {
            try
            {
                auto scenes = logic::SceneLogic().getScenes();
                return toJSONString(ActionResult<std::vector<rpcDto::SceneDto>>(scenes));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc get scene", "all", "failure", e.what());
                return toJSONString(ActionResult<std::string>(e.what()));
                ;
            }
        }

        std::string getExecuteLogs(const std::string &payload)
        {
            try
            {
                int lastId = 0;
                std::string limitDate;
                nlohmann::json requestParams = nlohmann::json::parse(payload);
                auto pageSize = requestParams["pageSize"].get<int>();
                if (requestParams.contains("lastId"))
                {
                    lastId = requestParams["lastId"].get<int>();
                }
                if (requestParams.contains("limitDate"))
                {
                    limitDate = requestParams["limitDate"].get<std::string>();
                }

                auto pageData = logic::SceneLogic().getExecuteLog(pageSize, lastId, limitDate);
                return toJSONString(ActionResult<rpcDto::PageDataDto<rpcDto::SceneExecLogDto>>(pageData));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc get scene execute log", "all", "failure", e.what());
                return toJSONString(ActionResult<std::string>(e.what()));
            }
        }

        std::string executeScene(const std::string &payload)
        {
            try
            {
                int sceneId = std::stoi(payload);
                auto result = logic::SceneLogic().execute(sceneId);
                return toJSONString(ActionResult<bool>(result));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc execute scene", "all", "failure", e.what());
                return toJSONString(ActionResult<bool>(e.what()));
            }
        }

        std::string toggleStatus(const std::string &payload)
        {
            try
            {
                nlohmann::json requestParams = nlohmann::json::parse(payload);
                int sceneId = requestParams["sceneId"].get<int>();
                bool status = requestParams["status"].get<bool>();
                bool result = logic::SceneLogic().toggle(sceneId, status);
                return toJSONString(ActionResult<bool>(result));
            }
            catch (const std::exception &e)
            {
                common::OperationLogger::logSystemError("rpc toggle scene", "all", "failure", e.what());
                return toJSONString(ActionResult<bool>(e.what()));
            }
        }
    };
}

#endif