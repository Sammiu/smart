#include <atomic>
#include <future>
#include <iostream>
#include <thread>
#include <chrono>
#include "thread_pool.h"
#include "lock_free_queue.h"

#include "pool.h"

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

int add(const int a, const int b)
{
    return a + b;
}

void sum(const int a, const int b)
{
    cout << "a=" << a << " b=" << b << " a+b=" << a + b << endl;
}

void print(const int a)
{
    cout << "index " << a - 1 << " =" << a << endl;
}

int main()
{

    // shared_ptr<pool> ptr = make_shared<pool>(4);
    // ptr->init();
    // std::function<void(int, int)> wtite = [ptr](int satrtNum, int endNum)
    // {
    //     for (int i = satrtNum; i <= endNum; i++)
    //     {
    //         ptr->enqueue(i);
    //     }
    //     cout << "write to queue finish" << endl;
    // };

    // thread thr1(wtite, 1, 1000000);
    // thread thr2(wtite, 500001, 1000000);
    // cout << "1" << endl;
    // thr1.join();
    // thr2.join();
    // cout << "2" << endl;
    // // sleep_for_milliseconds(2);
    // sleep(3);
    // ptr->shutdown();
    // cout << "3" << endl;


    shared_ptr<thread_pool> pool_ptr = make_shared<thread_pool>(2);
    pool_ptr->init();
    pool_ptr->enqueue(print, 1);
    pool_ptr->enqueue(print, 2);
    pool_ptr->enqueue(print, 3);

    pool_ptr->enqueue(sum, 10, 20);

    sleep(3);

    std::future<int> __future;
    pool_ptr->enqueue(__future, add, 1, 2);
    int result = __future.get();
    pool_ptr->shutdown();

    cout << "执行完毕" << endl;

    return 0;
}