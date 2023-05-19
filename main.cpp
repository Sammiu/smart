#include <atomic>
#include <iostream>
#include <thread>
#include <chrono>
#include "thread_pool.h"

using namespace std;

void sleep(const int &seconds)
{
    // sleep for seconds
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

void sleep_for_milliseconds(const int &milliseconds)
{
    // sleep for milliseconds
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void sum(const int a, const int b)
{
    cout << "a=" << a << " b=" << b << " a+b=" << a + b << endl;
}

int main()
{
    shared_ptr<thread_pool> pool_ptr = make_shared<thread_pool>(2);
    pool_ptr->init();
    pool_ptr->submit(sum, 10, 20);

    // sleep(3);
    pool_ptr->shutdown();

    cout << "执行完毕" << endl;

    return 0;
}