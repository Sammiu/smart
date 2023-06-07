#include "lock_free_queue.h"
#include "thread_pool.h"
#include "thread_worker.h"

using namespace std;

bool thread_worker::enqueue(task_func &func)
{
    return _queue.enqueue(func);
}

bool thread_worker::try_steal(task_func &func)
{
    return _queue.pop_back(func);
}

void thread_worker::notify_all()
{
    _condi_var.notify_all();
}

void thread_worker::notify_one()
{
    _condi_var.notify_one();
}

void thread_worker::run()
{
    int state;
    task_func func;
    shared_ptr<thread_pool> pool_ptr;
    while ((pool_ptr = _pool.lock()))
    {
        state = pool_ptr->_state.load();
        if (state >= pool_state::stop)
        {
            break;
        }

        if (_queue.empty())
        {
            if (pool_ptr->_queue.dequeue(func) || pool_ptr->work_steal(_index, func))
            {
                func();
                continue;
            }
            else if (state >= pool_state::shutdown)
                break;
            else
            {
                std::unique_lock<mutex> locker(_mtx);
                _condi_var.wait(locker);
            }
        }

        if (_queue.dequeue(func))
        {
            func();
        }
    }
}

int thread_worker::task_size()
{
    return _queue.size();
}