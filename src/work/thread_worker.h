#pragma once

#include <iostream>
#include <mutex>
#include <condition_variable>
#include "safe_queue.h"
#include "thread_pool.h"

using namespace std;

using task_func = std::function<void()>;
class thread_pool;

class thread_worker
{
private:
    int _index;
    weak_ptr<thread_pool> _pool;
    mutex _mtx;
    condition_variable _condi_var;
    safe_queue<task_func> _queue;

public:
    thread_worker(const int &index, weak_ptr<thread_pool> pool) : _index(index), _pool(pool) {}

    ~thread_worker()
    {
        cout << "thread_worker destructor" << endl;
    }

    bool try_steal(task_func &func);
    bool enqueue(task_func &func);
    void notify_all();
    void notify_one();
    void run();
    int task_size();
};
