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
    unsigned int thread_count_;
    vector<thread *> threads_;
    // task_work *worker_;
    void init();

public:
    explicit thread_pool(unsigned int &count)
    {
        cout << "thread_pool" << endl;
        this->thread_count_ = count;
        this->threads_.reserve(count);
        // this->callable_ = cb;
        this->init();
    };

    void shutdown();
};
