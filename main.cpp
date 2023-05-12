#include <atomic>
#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <signal.h>
#include <functional>
#include "thread_pool.h"
#include "lock_free_queue.h"
#include "safe_queue.h"

using namespace std;

void sleep(const int seconds)
{
    // sleep for 60 seconds
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

void sleep_for_milliseconds(const int milliseconds)
{
    // sleep for 60 seconds
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void sum(const int a, const int b)
{
    cout << "a=" << a << " b=" << b << " a+b=" << a + b << endl;
}

int main()
{

    std::atomic<int> read_count{0};
    lock_free_queue<int> queue;

    std::function<void(int, int)> func = [&queue](int satrtNum, int endNum)
    {
        for (size_t i = satrtNum; i <= endNum; i++)
        {
            queue.enqueue(i);
        }
    };

    thread thr1(func, 1, 500000);
    thread thr2(func, 500001, 1000000);

    std::function<void()> read_func = [&queue, &read_count]()
    {
        while (!queue.empty())
        {
            int value;
            bool dequeued = queue.dequeue(value);

            if (dequeued)
            {
                read_count.fetch_add(1);
            }
        }
    };

    thread thr3(read_func);
    thread thr4(read_func);

    thr3.join();
    thr4.join();

    thr1.join();
    thr2.join();

    cout << " write_count =  1000000" << endl;
    cout << " read_count =  " << read_count.load() << endl;

    // std::atomic<int> atmInt1(0);
    // std::atomic<int> atmInt2(0);
    // bool equal = atmInt1 == atmInt2;

    // thread_pool pool(2);
    // pool.init();
    // pool.submit(sum, 10, 20);

    // sleep(10);
    // pool.shutdown();

    cout << "执行完毕" << endl;

    return 0;
}