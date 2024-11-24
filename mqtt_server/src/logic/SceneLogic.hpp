#ifndef SCENE_LOGIC_HPP
#define SCENE_LOGIC_HPP

#include "SceneExecutor.hpp"
#include "dal/InfraredDal.hpp"
#include "dal/SceneDal.hpp"
#include "dal/SceneExecRecordDal.hpp"
#include "dal/SceneTriggerDal.hpp"
#include "dto/PageDataDto.hpp"
#include "dto/SceneDto.hpp"
#include "dto/SceneExecLogDto.hpp"
#include "dal/SceneActionDal.hpp"

#include <vector>

namespace logic
{
    class SceneLogic
    {
    public:
        SceneLogic(/* args */) {};
        ~SceneLogic() {};

        std::vector<rpcDto::SceneDto> getScenes()
        {
            std::vector<rpcDto::SceneDto> scenes;
            std::vector<dataAccess::SceneModel> models = dataAccess::SceneDal().getData();
            for (const auto &item : models)
            {
                rpcDto::SceneDto scene;
                scene.id = item.id;
                scene.name = item.name;
                scene.icon = item.icon;
                scene.enable = item.enable;
                scene.sort = item.sort;
                scene.lastExecutionTime = item.lastExecutionTime;
                scene.createTime = item.createDateTime;

                auto triggerTypes = dataAccess::SceneTriggerDal().getTypes(item.id);
                for (auto &type : triggerTypes)
                {
                    scene.triggers.insert(type);
                }

                scenes.push_back(scene);
            }
            return scenes;
        }

        rpcDto::PageDataDto<rpcDto::SceneExecLogDto> getExecuteLog(const int &pageSize, const int &lastId, const std::string &limitDate)
        {
            int nextLastId = lastId;
            std::vector<rpcDto::SceneExecLogDto> logs;
            dataAccess::SceneExecRecordDal dal;
            auto logData = dal.getData(pageSize, lastId, limitDate);
            for (const auto &item : logData)
            {
                rpcDto::SceneExecLogDto log;
                log.id = item.id;
                log.thingId = item.thingId;
                log.name = item.name;
                log.icon = item.icon;
                log.type = item.type;
                log.success = item.success;
                log.dateTime = item.dateTime;
                logs.push_back(log);
            }

            auto totalCount = dal.getTotalCount(nextLastId, limitDate);

             if (!logData.empty())
            {
                auto lastItem = std::prev(logData.end());
                nextLastId = lastItem->id;
            }

            return rpcDto::PageDataDto<rpcDto::SceneExecLogDto>(totalCount - logData.size() == 0, nextLastId, logs);
        }

        bool execute(const int &sceneId)
        {
            dataAccess::SceneExecRecordModel record;
            record.thingId = sceneId;
            record.type = "manual_click_trigger";
            try
            {
                std::set<unsigned int> visitedScenes;
                auto actions = processActions(sceneId, 1, visitedScenes);
                core::SceneExecutor::getInstance().submit(actions);

                record.success = true;
                dataAccess::SceneExecRecordDal().insertData(record);

                return true;
            }
            catch (const std::exception &e)
            {
                record.success = false;
                dataAccess::SceneExecRecordDal().insertData(record);
                return false;
            }
        }

        bool toggle(const int &sceneId, const bool &status)
        {
            return dataAccess::SceneDal().updateStatus(sceneId, status);
        }

        std::vector<dataAccess::SceneTaskAction> processActions(const int &sceneId, int level, std::set<unsigned int> &visitedScenes)
        {
            dataAccess::InfraredDal infraredDal;
            auto actions = dataAccess::SceneActionDal().getTaskActions(sceneId);
            for (auto &action : actions)
            {
                if (action.execType == smart::global::SMART_DEVICE_ACTION)
                {
                    action.command = infraredDal.getCommand(action.thingId, action.ctlAttr);
                }
                else if (action.execType == smart::global::SMART_SCENE_ACTION && action.sceneType == smart::global::SMART_SCENE_EXECUTE)
                {
                    if (visitedScenes.count(action.thingId) > 0) // 对场景之间的触发依赖关系进行分析，如果检测到场景之间存在循环依赖，则禁止这些场景同时激活或触发
                        throw std::runtime_error("the scene has a circular dependency.");
                    else
                        visitedScenes.insert(action.thingId);

                    if (level < 6) // 设定一个最大嵌套层级，如5层。如果当前嵌套深度达到最大值，则不允许再嵌套新的场景。
                    {
                        auto nestedScene = processActions(action.thingId, level + 1, visitedScenes);
                        action.nestedScene = std::move(nestedScene);
                    }
                }
            }
            return actions;
        }
    };
}

#endif