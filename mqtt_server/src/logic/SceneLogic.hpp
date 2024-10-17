#ifndef SCENE_LOGIC_HPP
#define SCENE_LOGIC_HPP

#include "dal/SceneDal.hpp"
#include "dal/SceneTriggerDal.hpp"
#include "dto/SceneDto.hpp"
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
    };
}

#endif