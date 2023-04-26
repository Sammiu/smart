#pragma once

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <functional>
#include "task_work.h"

using namespace std;

class thread_pool
{

private:
    int _thread_count;
    task_work *_worker;
    std::function<void()> _callable;
    vector<thread> _threads;
    void init();

public:
    explicit thread_pool(int &&count, task_work *worker, std::function<void()> callable)
        : _thread_count(count), _worker(worker), _callable(callable)
    {
        this->_threads.reserve(count);
        this->init();
    };

    ~thread_pool()
    {
        if (_worker)
        {
            _worker = nullptr;
        }

        cout << "thread pool destructor" << endl;
    }

    void shutdown();
};
