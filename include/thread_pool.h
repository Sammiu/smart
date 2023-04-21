#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <functional>
#include "task_work.h"
// #include "src/work/task_work.h"
// #include "/src/work/task_work.h"

using namespace std;

class thread_pool
{

private:
    std::function<void()> callable_;
    unsigned int thread_count_;
    vector<thread *> threads_;
    void init();

public:
    explicit thread_pool(unsigned int &count, std::function<void()> callable)
    {
        this->thread_count_ = count;
        this->threads_.reserve(count);
        this->callable_ = callable;
        this->init();
    };

    void shutdown();
};
