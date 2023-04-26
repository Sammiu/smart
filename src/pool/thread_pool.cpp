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
    for (thread &thr : this->_threads)
    {
        if (thr.joinable())
        {
            thr.join();
        }
    }
}