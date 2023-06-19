#pragma once

#include <iostream>
#include <mutex>
#include <condition_variable>
#include "SafeQueue.h"
#include "ThreadPool.h"

using namespace std;

using task_func = std::function<void()>;
class ThreadPool;

class ThreadWorker
{
private:
    int _index;
    weak_ptr<ThreadPool> _pool;
    mutex _mtx;
    condition_variable _condi_var;
    SafeQueue<task_func> _queue;

public:
    ThreadWorker(const int &index, weak_ptr<ThreadPool> pool) : _index(index), _pool(pool) {}

    ~ThreadWorker()
    {
        cout << "thread_worker destructor" << endl;
    }

    bool trySteal(task_func &func);
    bool enqueue(task_func &func);
    void notifyAll();
    void notifyOne();
    void run();
    int taskSize();
};
