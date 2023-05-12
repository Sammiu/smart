#include <iostream>
#include <future>
#include <functional>
#include <thread>
#include "thread_pool.h"
#include "thread_worker.h"
#include "safe_queue.h"

void thread_pool::init()
{

    for (int i = 0; i < _size; i++)
    {
        thread_worker *worker = new thread_worker(&_queues[i]);
        this->_workers[i] = worker;
        this->_threads[i] = std::thread(std::bind(&thread_worker::run, worker));
    }
}

void thread_pool::shutdown()
{

    for (auto *worker : _workers)
    {
        worker->shutdown();
    }

    for (int i = 0; i < _size; i++)
    {
        if (this->_threads[i].joinable())
        {
            this->_threads[i].join();
        }
    }
}

void thread_pool::shutdownNow()
{
    for (auto *worker : _workers)
    {
        worker->shutdown();
    }

    for (int i = 0; i < _size; i++)
    {
        if (this->_threads[i].joinable())
        {
            this->_threads[i].join();
        }
    }
}
