#pragma once

#include <atomic>
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <functional>
#include <future>
#include <condition_variable>
#include "safe_queue.h"
#include "task_item.h"
#include "thread_worker.h"

using namespace std;

class thread_pool
{
private:
    int _size;
    int _state;
    vector<thread> _threads;
    vector<safe_queue<task_item *>> _queues;
    vector<atomic<int>> _queue_size_array;
    vector<thread_worker *> _workers;

public:
    friend class thread_worker;

public:
    thread_pool(int &&poolSize) : _size(poolSize),
                                  _state(0),
                                  _threads(vector<thread>(poolSize)),
                                  _queues(vector<safe_queue<task_item *>>(poolSize)),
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
        auto func = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
        auto task_ptr = std::make_shared<std::packaged_task<decltype(f(args...))()>>(func);
        auto task_item_ptr = new task_item([task_ptr]()
                                           { (*task_ptr)(); });

        safe_queue<task_item *> &queue = _queues.at(0);
        queue.enqueue(task_item_ptr);

        for (auto *worker : _workers)
        {
            worker->notify_one();
        }

        return task_ptr->get_future();
    }
};
