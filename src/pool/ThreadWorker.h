#pragma once

#include <iostream>
#include "SafeQueue.h"
#include "ThreadPool.h"

using task_func = std::function<void()>;
class ThreadPool;

class ThreadWorker
{
private:
    int _index;
    std::weak_ptr<ThreadPool> _pool;
    std::mutex _mtx;
    std::condition_variable _condi_var;
    SafeQueue<task_func> _queue;

public:
    ThreadWorker(const int &index, std::weak_ptr<ThreadPool> pool) : _index(index), _pool(pool) {}

    ~ThreadWorker()  { }

    bool trySteal(task_func &func);
    bool enqueue(task_func &func);
    void notifyAll();
    void notifyOne();
    void run();
    int taskSize();
};
