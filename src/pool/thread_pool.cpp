#include <iostream>
#include <thread>
#include <vector>
#include "thread_pool.h"

void thread_pool::init()
{
    for (int i = 0; i < _thread_count; i++)
    {
        this->_threads[i] = thread(this->_callable);
    }
}

void thread_pool::shutdown()
{
    _worker->set_shutdown(true);
    for (int i = 0; i < _thread_count; i++)
    {
        if (this->_threads[i].joinable())
        {
            this->_threads[i].join();
        }
    }
}