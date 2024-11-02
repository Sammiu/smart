#ifndef DEVICE_LOGIC_HPP
#define DEVICE_LOGIC_HPP

#include "BluetoothSender.hpp"
#include "dal/FeatDefDal.hpp"
#include "dal/InfraredDal.hpp"
#include "dto/DeviceDto.hpp"
#include "dal/DeviceDal.hpp"
#include "dal/FeatDefDal.hpp"
#include <vector>

namespace logic
{
    class DeviceLogic
    {
    public:
        DeviceLogic(/* args */) {};
        ~DeviceLogic() {};

        std::vector<rpcDto::DeviceDto> getDevices()
        {
            dataAccess::FeatDefDal featDal;
            std::vector<rpcDto::DeviceDto> devices;
            std::vector<dataAccess::DeviceModel> models = dataAccess::DeviceDal().getData();
            for (const auto &item : models)
            {
                rpcDto::DeviceDto dev;
                dev.id = item.id;
                dev.productId = item.productId;
                dev.spaceId = item.spaceId;
                dev.sName = item.spaceName;
                dev.name = item.name;
                dev.protocol = item.protocol;
                dev.mac = item.mac;
                dev.categoryKey = item.categoryKey;
                dev.createTime = item.createDateTime;

                auto feats = featDal.getDataByProductId(item.productId);
                for (auto &feat : feats)
                {
                    if (feat.dataSpecs.empty())
                    {
                        std::unordered_map<std::string, std::string> spec;
                        for (auto &map : feat.dataSpecsList)
                        {
                            auto key = map["name"];
                            spec[key] = map["value"];
                        }
                        dev.specs[feat.identifier] = spec;
                    }
                    else
                    {
                        dev.specs[feat.identifier] = feat.dataSpecs;
                    }
                }
                devices.push_back(dev);
            }
            return devices;
        }

        bool control(const int &devId, const std::string ctrlKey)
        {
            dataAccess::DeviceModel device;
            if (dataAccess::DeviceDal().getDeviceById(devId, device))
            {
                std::string command = dataAccess::InfraredDal().getCommand(devId, ctrlKey);
                if (!device.mac.empty() && !command.empty())
                {
                    core::BluetoothAction action(device.mac, command);
                    core::BluetoothSender::getIns().enqueue(action);
                }
            }

            return true;
        }

        //     bool execute(const int &sceneId)
        //     {
        //         dataAccess::SceneExecRecordModel record;
        //         record.thingId = sceneId;
        //         record.type = "manual_click_trigger";
        //         try
        //         {
        //             std::set<unsigned int> visitedScenes;
        //             auto actions = processActions(sceneId, 1, visitedScenes);
        //             // core::SceneExecutor::getInstance().submit(actions);

        //             record.success = true;
        //             dataAccess::SceneExecRecordDal().insertData(record);

        //             return true;
        //         }
        //         catch (const std::exception &e)
        //         {
        //             record.success = false;
        //             dataAccess::SceneExecRecordDal().insertData(record);
        //             return false;
        //         }
        //     }

        //     bool toggle(const int &sceneId, const bool &status)
        //     {
        //         return dataAccess::SceneDal().updateStatus(sceneId, status);
        //     }

        //     std::vector<dataAccess::SceneTaskAction> processActions(const int &sceneId, int level, std::set<unsigned int> &visitedScenes)
        //     {
        //         dataAccess::InfraredDal infraredDal;
        //         auto actions = dataAccess::SceneActionDal().getTaskActions(sceneId);
        //         for (auto &action : actions)
        //         {
        //             if (action.execType == smart::utils::SMART_DEVICE_ACTION)
        //             {
        //                 action.command = infraredDal.getCommand(action.thingId, action.ctlAttr);
        //             }
        //             else if (action.execType == smart::utils::SMART_SCENE_ACTION && action.sceneType == smart::utils::SMART_SCENE_EXECUTE)
        //             {
        //                 if (visitedScenes.count(action.thingId) > 0) // 对场景之间的触发依赖关系进行分析，如果检测到场景之间存在循环依赖，则禁止这些场景同时激活或触发
        //                     throw std::runtime_error("the scene has a circular dependency.");
        //                 else
        //                     visitedScenes.insert(action.thingId);

        //                 if (level < 6) // 设定一个最大嵌套层级，如5层。如果当前嵌套深度达到最大值，则不允许再嵌套新的场景。
        //                 {
        //                     auto nestedScene = processActions(action.thingId, level + 1, visitedScenes);
        //                     action.nestedScene = std::move(nestedScene);
        //                 }
        //             }
        //         }
        //         return actions;
        //     }
    };
}

#endif