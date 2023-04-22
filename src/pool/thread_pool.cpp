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
    cout << "thread join 1" << endl;
    worker->set_shutdown(true);
    for (thread *thr : this->threads_)
    {
        cout << "thread join 2" << endl;
        if (thr->joinable())
        {
            cout << "thread join 3" << endl;
            thr->join();
        }
    }
}