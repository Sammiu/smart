#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <signal.h>
#include "thread_pool.h"
#include "task_work.h"
#include "task_queue.h"
#include "task_item.h"

using namespace std;

using task = task_item<int>;
using m_queue_task = task_queue<shared_ptr<task>>;

void sleep()
{
    // sleep for 60 seconds
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

int main()
{
    shared_ptr<m_queue_task> ptr_queue = make_shared<m_queue_task>();
    shared_ptr<task> item = make_shared<task>(1);
    shared_ptr<task> item2 = make_shared<task>(2);
    shared_ptr<task> item3 = make_shared<task>(3);
    shared_ptr<task> item4 = make_shared<task>(4);
    shared_ptr<task> item5 = make_shared<task>(5);
    shared_ptr<task> item6 = make_shared<task>(6);
    shared_ptr<task> item7 = make_shared<task>(7);
    shared_ptr<task> item8 = make_shared<task>(8);
    shared_ptr<task> item9 = make_shared<task>(9);
    shared_ptr<task> item10 = make_shared<task>(10);

    ptr_queue->enqueue(item);
    ptr_queue->enqueue(item2);
    ptr_queue->enqueue(item3);
    ptr_queue->enqueue(item4);
    ptr_queue->enqueue(item5);
    ptr_queue->enqueue(item6);
    ptr_queue->enqueue(item7);
    ptr_queue->enqueue(item8);
    ptr_queue->enqueue(item9);
    ptr_queue->enqueue(item10);

    task_work worker(ptr_queue);
    std::function<void()> func = std::bind(&task_work::start_work, &worker);
    thread_pool pool(2, &worker, func);

    sleep();
    pool.shutdown();

    cout << "执行完毕" << endl;

    return 0;
}