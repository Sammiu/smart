#pragma once

#include <atomic>
#include <future>
#include <functional>
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <condition_variable>
#include "safe_queue.h"
#include "thread_worker.h"

using namespace std;

const unsigned int MAX_TASK_STEAL_RANGE = 1;

enum enqueue_policy_order
{
    polling = 1,
    least = 3
};

enum pool_state
{
    running = 1,
    shutdown = 2,
    stop = 3,
    tidying = 4,
    terminated = 5
};

class thread_pool : public enable_shared_from_this<thread_pool>
{

public:
    friend class thread_worker;

private:
    size_t _size;
    enqueue_policy_order _order;
    atomic<int> _polling;
    atomic<int> _state;
    vector<thread> _threads;
    vector<thread_worker *> _workers;
    safe_queue<task_func> _queue;

    void advance_run_state(const int &state);
    void set_workers_joinable();
    int schedule_id();
    void wakeup_all_worker();

public:
    thread_pool(size_t &&poolSize) : _size(poolSize < 1 ? 1 : poolSize),
                                  _order(enqueue_policy_order::polling),
                                  _polling(0),
                                  _state(pool_state::running),
                                  _threads(vector<thread>(poolSize)),
                                  _workers(vector<thread_worker *>(poolSize)) {}

    thread_pool(size_t &&poolSize, enqueue_policy_order &&order) : _size(poolSize < 1 ? 1 : poolSize),
                                                                _order(order),
                                                                _polling(0),
                                                                _state(pool_state::running),
                                                                _threads(vector<thread>(poolSize)),
                                                                _workers(vector<thread_worker *>(poolSize)) {}

    ~thread_pool()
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

    thread_pool(const thread_pool &) = delete;
    thread_pool(const thread_pool &&) = delete;
    thread_pool &operator=(const thread_pool &) = delete;
    thread_pool &operator=(const thread_pool &&) = delete;

    void init();
    void shutdown();
    void shutdownNow();
    bool work_steal(const int &thread_index, task_func &task);

    template <typename F, typename... Args, typename ResultType>
    bool commit(std::future<ResultType> &__future, F &&f, Args &&...args)
    {
        if (_state > pool_state::running)
        {
            return false;
        }

        auto func = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
        auto task_ptr = std::make_shared<std::packaged_task<decltype(f(args...))()>>(func);
        task_func _task_func = [task_ptr]()
        { (*task_ptr)(); };

        int worker_index = schedule_id();

        if (_workers[worker_index]->enqueue(_task_func) || _queue.enqueue(_task_func))
        {
            __future = task_ptr->get_future();
            wakeup_all_worker();
            return true;
        }
        return false;
    }

    template <typename F, typename... Args>
    bool commit(F &&f, Args &&...args)
    {
        if (_state > pool_state::running)
        {
            return false;
        }

        auto func = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
        task_func _task_func = [func]()
        { func(); };

        int worker_index = schedule_id();
        if (_workers[worker_index]->enqueue(_task_func) || _queue.enqueue(_task_func))
        {
            wakeup_all_worker();
            return true;
        }

        return false;
    }
};
