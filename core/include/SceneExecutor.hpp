#ifndef SCENE_EXECUTOR_HPP
#define SCENE_EXECUTOR_HPP

#include <future>
#include <mutex>
#include <unordered_map>

#include "Constants.hpp"
#include "dal/SceneDal.hpp"
#include "model/SceneTask.hpp"
#include "BluetoothSender.hpp"
#include "util/OperationLogger.hpp"

namespace core
{
    typedef std::pair<std::future<void>, std::shared_ptr<dataAccess::SceneTask>> AsyncTaskPair;

    class SceneExecutor
    {
    private:
        std::atomic<bool> _stopFlag;
        std::unordered_map<std::string, AsyncTaskPair> _taskFutures;
        std::mutex _mutex;

        std::string hexStringToBytes(const std::string &hexString);

    public:
        SceneExecutor();
        ~SceneExecutor();

        SceneExecutor(const SceneExecutor &) = delete;
        SceneExecutor &operator=(const SceneExecutor &) = delete;

        static SceneExecutor &getInstance()
        {
            static SceneExecutor instance;
            return instance;
        }

        void cancelTask(const std::string &taskId);
        std::string submit(const std::vector<dataAccess::SceneTaskAction> &actions);

    private:
        std::string genertateTaskId();
        void executeActions(std::atomic<bool> &cancelFlag, const std::vector<dataAccess::SceneTaskAction> &actions);
        void executeTask(std::shared_ptr<dataAccess::SceneTask> task);
        void sendControlCode(dataAccess::SceneTaskAction taskAction);
    };
}

#endif