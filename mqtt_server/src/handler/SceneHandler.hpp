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

            auto executeHandler = std::make_shared<rpc::HandlerMessage>(std::bind(&SceneHandler::executeScene, this, std::placeholders::_1));
            handlers.emplace_back("request/math/scene/execute", executeHandler);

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
                return toJSONString(ActionResult<std::vector<rpcDto::SceneDto>>(e.what()));
            }
        }

        std::string executeScene(const std::string &payload)
        {
            return "";
        }
    };
}

#endif