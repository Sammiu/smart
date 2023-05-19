#pragma once

#include <atomic>
#include <iostream>
#include <thread>
#include <mutex>
#include <memory>
#include <vector>
#include <functional>
#include <future>
#include <condition_variable>
#include "lock_free_queue.h"
#include "thread_worker.h"

using namespace std;

enum pool_run_state
{
    running = 1,
    shutdown = 2,
    stop = 3,
    tidying = 4,
    terminated = 5
};

enum pool_order
{

};

class thread_pool : public enable_shared_from_this<thread_pool>
{

public:
    friend class thread_worker;

private:
    int _size;
    atomic<int> _state;
    vector<thread> _threads;
    vector<lock_free_queue<task_func>> _queues;
    vector<atomic<int>> _queue_size_array;
    vector<thread_worker *> _workers;

    void advanceRunState(const int &state);
    void setWorkersJoinable();
    void enqueue(const int &queue_index, task_func &task);
    void increment_queue_size(atomic<int> &queue_size);
    void decrement_queue_size(atomic<int> &queue_size);

public:
    thread_pool(int &&poolSize) : _size(poolSize),
                                  _state(pool_run_state::running),
                                  _threads(vector<thread>(poolSize)),
                                  _queues(vector<lock_free_queue<task_func>>(poolSize)),
                                  _queue_size_array(vector<atomic<int>>(poolSize)),
                                  _workers(vector<thread_worker *>(poolSize))
    {
    }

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

    template <typename F, typename... Args>
    auto submit(F &&f, Args &&...args) -> std::future<decltype(f(args...))>
    {
        // if (_state < pool_run_state::shutdown)
        // {
        //     return;
        // }

        auto func = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
        auto task_ptr = std::make_shared<std::packaged_task<decltype(f(args...))()>>(func);
        task_func _task_func = [task_ptr]()
        { (*task_ptr)(); };

        int queue_index = 0;

        enqueue(queue_index, _task_func);
        increment_queue_size(_queue_size_array.at(queue_index));

        auto *worker = _workers.at(0);
        if (worker)
        {
            worker->notify_all();
        }

        return task_ptr->get_future();
    }
};
