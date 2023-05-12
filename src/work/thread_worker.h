#pragma once

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "safe_queue.h"
#include "task_item.h"
#include "thread_pool.h"

using namespace std;

class thread_worker
{
private:
    bool _shutdown;
    safe_queue<task_item *> *_queue;
    mutex _mtx;
    condition_variable _condi_var;

public:
    thread_worker(safe_queue<task_item *> *queue) : _shutdown(false), _queue(queue) {}

    ~thread_worker()
    {
        cout << "thread_worker destructor" << endl;
        if (this->_queue)
        {
            this->_queue = nullptr;
        }
    }

    void notify_one()
    {
        _condi_var.notify_one();
    }

    void shutdown()
    {
        _shutdown = true;
        _condi_var.notify_one();
    }

    void run()
    {
        bool dequeued;
        task_item *task_item_ptr;
        while (!_shutdown)
        {
            if (_queue->empty())
            {
                cout << "thread worker run -- 1" << endl;
                std::unique_lock<mutex> locker(_mtx);
                _condi_var.wait(locker);
            }

            cout << "thread worker run -- 2" << endl;

            dequeued = _queue->dequeue(task_item_ptr);

            if (dequeued)
            {
                cout << "queue dequeued" << endl;
                task_item_ptr->_func();
                delete task_item_ptr;
            }
        }
    }
};
