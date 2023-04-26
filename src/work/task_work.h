#pragma once

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "task_item.h"
#include "task_queue.h"

using namespace std;

class task_work
{
    using queue = task_queue<shared_ptr<task_item<int>>>;

private:
    shared_ptr<queue> _queue;
    bool _is_shudown;
    mutex _mtx;
    condition_variable _condi_var;

public:
    task_work(shared_ptr<queue> q) : _queue(q)
    {
    }

    ~task_work()
    {
        cout << "task work destructor" << endl;
    }

    void start_work()
    {
        bool dequeued;
        shared_ptr<task_item<int>> task;
        while (!_is_shudown)
        {
            {
                std::unique_lock<mutex> locker(_mtx);
                while (!_is_shudown && _queue->empty())
                {
                    cout << "wait" << endl;
                    _condi_var.wait(locker);
                }
                dequeued = _queue->try_top(task);
            }

            if (dequeued)
                cout << "process task item " << task->getData() << endl;
        }
    }

    void set_shutdown(bool is_shutwodn)
    {
        _is_shudown = is_shutwodn;
        _condi_var.notify_all();
    }
};
