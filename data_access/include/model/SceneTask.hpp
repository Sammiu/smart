#ifndef SCENE_TASK_HPP
#define SCENE_TASK_HPP

#include <atomic>
#include <string>
#include <vector>

#include "SceneTaskAction.hpp"

namespace dataAccess
{
    struct SceneTask
    {
        SceneTask() : cancelFlag(false) {}
        SceneTask(const std::string &id, const std::vector<SceneTaskAction> &act, bool cancel)
            : taskId(id), actions(act), cancelFlag(cancel) {}

        std::string taskId;
        std::vector<SceneTaskAction> actions;
        std::atomic<bool> cancelFlag;

        // SceneTask &operator=(const SceneTask &other)
        // {
        //     if (this != &other)
        //     {
        //         taskId = other.taskId;
        //         actions = other.actions;
        //         cancelFlag.store(other.cancelFlag.load());
        //     }
        //     return *this;
        // }

        // SceneTask(SceneTask &&other) noexcept
        //     : taskId(std::move(other.taskId)), actions(std::move(other.actions)), cancelFlag(other.cancelFlag.load())
        // {
        //     other.cancelFlag.store(false);
        // }

        // SceneTask &operator=(SceneTask &&other) noexcept
        // {
        //     if (this != &other)
        //     {
        //         taskId = std::move(other.taskId);
        //         actions = std::move(other.actions);
        //         cancelFlag.store(other.cancelFlag.load());
        //         other.cancelFlag.store(false);
        //     }
        //     return *this;
        // }
    };
}

#endif