#pragma once

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "lock_free_queue.h"
#include "thread_pool.h"

using namespace std;

using task_func = std::function<void()>;
class thread_pool;

class thread_worker
{
private:
    int _queue_index;
    weak_ptr<thread_pool> _pool;
    mutex _mtx;
    condition_variable _condi_var;

public:
    thread_worker(int &index, weak_ptr<thread_pool> pool) : _queue_index(index), _pool(pool) {}

    ~thread_worker()
    {
        cout << "thread_worker destructor" << endl;
    }

    void notify_all();
    void notify_one();
    void run();
};
