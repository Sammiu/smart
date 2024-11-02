#include "SceneExecutor.hpp"

namespace core
{
    SceneExecutor::SceneExecutor() : _stopFlag(false)
    {
    }

    SceneExecutor::~SceneExecutor()
    {
        _stopFlag.store(true);
        {
            std::lock_guard<std::mutex> lock(_mutex);
            for (auto &pair : _taskFutures)
            {
                pair.second.first.wait();
            }
        }
    }

    void SceneExecutor::cancelTask(const std::string &taskId)
    {
        std::lock_guard<std::mutex> lock(_mutex);

        auto it = _taskFutures.find(taskId);
        if (it != _taskFutures.end())
        {
            it->second.second->cancelFlag.store(true);
        }
    }

    std::string SceneExecutor::submit(const std::vector<dataAccess::SceneTaskAction> &actions)
    {
        auto taskId = genertateTaskId();
        auto task = std::make_shared<dataAccess::SceneTask>(taskId, actions, false);

        {
            std::lock_guard<std::mutex> lock(_mutex);
            auto fut = std::async(std::launch::async, &SceneExecutor::executeTask, this, task);
            _taskFutures.emplace(taskId, std::make_pair(std::move(fut), task));
        }

        return taskId;
    }

    std::string SceneExecutor::genertateTaskId()
    {
        static int counter = 0;
        std::stringstream ss;
        ss << "task-" << std::setw(4) << std::setfill('0') << counter++;
        return ss.str();
    }

    void SceneExecutor::executeActions(std::atomic<bool> &cancelFlag, const std::vector<dataAccess::SceneTaskAction> &actions)
    {
        for (auto &action : actions)
        {
            if (cancelFlag.load() || _stopFlag.load())
                return;

            if (action.execType == smart::global::SMART_DEVICE_ACTION)
            {
                sendControlCode(action);
            }
            else if (action.execType == smart::global::SMART_SCENE_ACTION)
            {
                if (action.sceneType == smart::global::SMART_SCENE_DISABLE)
                {
                    dataAccess::SceneDal().updateStatus(action.thingId, false);
                }
                else if (action.sceneType == smart::global::SMART_SCENE_ENABLE)
                {
                    dataAccess::SceneDal().updateStatus(action.thingId, true);
                }
                else if (action.sceneType == smart::global::SMART_SCENE_EXECUTE)
                {
                    executeActions(cancelFlag, action.nestedScene);
                }
            }
        }
    }

    void SceneExecutor::executeTask(std::shared_ptr<dataAccess::SceneTask> task)
    {
        this->executeActions(task->cancelFlag, task->actions);

        // 任务执行完毕后从 futures map 中移除
        std::thread([this, taskId = task->taskId]()
                    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::lock_guard<std::mutex> lock(_mutex);
        _taskFutures.erase(taskId);

         common::OperationLogger::logFuntionInfo("SceneExecutor","executeTask taskId " + taskId,"success"); })
            .detach();
    }

    void SceneExecutor::sendControlCode(dataAccess::SceneTaskAction taskAction)
    {
        std::string packet = hexStringToBytes(taskAction.command);
        core::BluetoothAction action(taskAction.macAddress, packet);
        BluetoothSender::getIns().enqueue(action);
    }

    std::string SceneExecutor::hexStringToBytes(const std::string &hexString)
    {
        std::istringstream iss(hexString);
        std::string token;
        std::vector<unsigned char> bytes;

        while (iss >> std::setw(2) >> token)
        {
            unsigned char byte = std::stoi(token, nullptr, 16);
            bytes.push_back(byte);
        }

        return std::string(bytes.begin(), bytes.end());
    }
}