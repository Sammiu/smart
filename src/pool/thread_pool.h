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
    int thread_count_;
    task_work *worker;
    std::function<void()> callable_;
    vector<thread *> threads_;
    void init();

public:
    explicit thread_pool(int &&count, task_work *worker, std::function<void()> callable)
        : thread_count_(count), worker(worker), callable_(callable)
    {
        this->threads_.reserve(count);
        this->init();
    };

    ~thread_pool()
    {
        if (!worker)
        {
            delete worker;
            worker = nullptr;
        }

        for (int i = 0; i < thread_count_; i++)
        {
            thread *thr = threads_[i];
            delete thr;
            thr = nullptr;
        }
        cout << "thread pool destructor" << endl;
    }

    void shutdown();
};
