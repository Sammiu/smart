#pragma once

#include <atomic>
#include <future>
#include <functional>
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <condition_variable>
#include "SafeQueue.h"
#include "ThreadWorker.h"

using namespace std;

const unsigned int MAX_TASK_STEAL_RANGE = 1;

enum class EnqueuePolicyOrder
{
    polling = 1,
    least = 3
};

enum PoolState
{
    running = 1,
    shutdown = 2,
    stop = 3,
    tidying = 4,
    terminated = 5
};

class ThreadPool : public enable_shared_from_this<ThreadPool>
{

public:
    friend class ThreadWorker;

private:
    size_t _size;
    EnqueuePolicyOrder _order;
    atomic<int> _polling;
    atomic<PoolState> _state;
    vector<thread> _threads;
    vector<ThreadWorker *> _workers;
    SafeQueue<task_func> _queue;

    void advanceRunState(const PoolState &state);
    void setWorkersJoinable();
    int scheduleId();
    void wakeupAllWorker();

public:
    ThreadPool(size_t &&poolSize) : _size(poolSize < 1 ? 1 : poolSize),
                                  _order(EnqueuePolicyOrder::polling),
                                  _polling(0),
                                  _state(PoolState::running),
                                  _threads(vector<thread>(poolSize)),
                                  _workers(vector<ThreadWorker *>(poolSize)) {}

    ThreadPool(size_t &&poolSize, EnqueuePolicyOrder &&order) : _size(poolSize < 1 ? 1 : poolSize),
                                                                _order(order),
                                                                _polling(0),
                                                                _state(PoolState::running),
                                                                _threads(vector<thread>(poolSize)),
                                                                _workers(vector<ThreadWorker *>(poolSize)) {}

    ~ThreadPool()
    {
        for (auto *woker : _workers)
        {
            if (woker)
            {
                delete woker;
                woker = nullptr;
            }
        }

        cout << "thread pool destructor" << endl;
    }

    ThreadPool(const ThreadPool &) = delete;
    ThreadPool(const ThreadPool &&) = delete;
    ThreadPool &operator=(const ThreadPool &) = delete;
    ThreadPool &operator=(const ThreadPool &&) = delete;

    void init();
    void shutdown();
    void shutdownNow();
    bool workSteal(const int &thread_index, task_func &task);

    template <typename F, typename... Args, typename ResultType>
    bool commit(std::future<ResultType> &__future, F &&f, Args &&...args)
    {
        if (_state > PoolState::running)
        {
            return false;
        }

        auto func = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
        auto task_ptr = std::make_shared<std::packaged_task<decltype(f(args...))()>>(func);
        task_func _task_func = [task_ptr]()
        { (*task_ptr)(); };

        int worker_index = scheduleId();

        if (_workers[worker_index]->enqueue(_task_func) || _queue.enqueue(_task_func))
        {
            __future = task_ptr->get_future();
            wakeupAllWorker();
            return true;
        }
        return false;
    }

    template <typename F, typename... Args>
    bool commit(F &&f, Args &&...args)
    {
        if (_state > PoolState::running)
        {
            return false;
        }

        auto func = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
        task_func _task_func = [func]()
        { func(); };

        int worker_index = scheduleId();
        if (_workers[worker_index]->enqueue(_task_func) || _queue.enqueue(_task_func))
        {
            wakeupAllWorker();
            return true;
        }

        return false;
    }
};
