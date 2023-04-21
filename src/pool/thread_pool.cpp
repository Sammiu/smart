#include <iostream>
#include <thread>
#include <vector>
#include "thread_pool.h"

void thread_pool::init()
{
    for (int i = 0; i < thread_count_; i++)
    {
        thread *thr = new thread(this->callable_);
        this->threads_.push_back(thr);
    }
}

void thread_pool::shutdown()
{
    for (thread *thr : this->threads_)
    {
        if (thr->joinable())
        {
            thr->join();
        }
    }
}