#include "lock_free_queue.h"
#include "thread_pool.h"
#include "thread_worker.h"

using namespace std;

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
        if (state >= pool_run_state::stop)
        {
            return;
        }

        lock_free_queue<task_func> &queue = pool_ptr->_queues.at(_queue_index);
        if (queue.empty())
        {
            if (state >= pool_run_state::shutdown)
            {
                return;
            }
            std::unique_lock<mutex> locker(_mtx);
            _condi_var.wait(locker);
        }

        if (queue.dequeue(func))
        {
            func();
            pool_ptr->decrement_queue_size(pool_ptr->_queue_size_array[_queue_index]);
        }
    }
}