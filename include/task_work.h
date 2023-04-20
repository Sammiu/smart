#include <iostream>
#include <vector>
#include <thread>
#include "task_item.h"
#include "task_queue.h"

using namespace std;

class task_work
{
private:
    task_queue<int> *_task_queue;
    bool _is_shudown;

public:
    task_work(task_queue<int> *queue) : _task_queue(queue)
    {
    }

    void start_work()
    {
        std::cout << "thead id " << this_thread::get_id() << std::endl;
        while (!_is_shudown)
        {
            task_item<int> item = _task_queue->try_top();
        }
    }

    void set_shutdown(bool is_shutwodn)
    {
        _is_shudown = is_shutwodn;
    }
};
