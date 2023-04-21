#include <iostream>
#include "thread_pool.h"
#include "task_work.h"

using namespace std;

int main()
{
    unsigned int count = 8;
    task_work worker;
    std::function<void()> func = std::bind(&task_work::start_work, &worker);
    thread_pool pool(count, func);
    return 0;
}