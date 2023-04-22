#pragma once

#include <iostream>
#include <vector>
#include <thread>
#include "task_item.h"
#include "task_queue.h"

using namespace std;

class task_work
{
    using queue = task_queue<shared_ptr<task_item<int>>>;

private:
    shared_ptr<queue> _queue;
    bool _is_shudown;

public:
    task_work(shared_ptr<queue> q) : _queue(q)
    {
    }

    void start_work()
    {
        while (!_is_shudown)
        {
            shared_ptr<task_item<int>> item = _queue->try_top();
            cout << "process task item " << item->getData() << endl;
        }
    }

    void set_shutdown(bool is_shutwodn)
    {
        _is_shudown = is_shutwodn;
    }
};
