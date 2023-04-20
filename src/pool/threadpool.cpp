#include <iostream>
#include <thread>
#include <vector>
#include "thread_pool.h"

void thread_pool::init()
{
    for (int i = 0; i < thread_count_; i++)
    {
        std::cout << "create thread befor" << std::endl;

        thread *thr = new thread();
        std::cout << "create thread after" << std::endl;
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