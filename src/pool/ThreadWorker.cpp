#include "ThreadPool.h"
#include "ThreadWorker.h"

using namespace std;

bool ThreadWorker::enqueue(task_func &func)
{
    return _queue.enqueue(func);
}

bool ThreadWorker::trySteal(task_func &func)
{
    return _queue.pop_back(func);
}

void ThreadWorker::notifyAll()
{
    _condi_var.notify_all();
}

void ThreadWorker::notifyOne()
{
    _condi_var.notify_one();
}

void ThreadWorker::run()
{
    PoolState state;
    task_func func;
    shared_ptr<ThreadPool> pool_ptr;
    while ((pool_ptr = _pool.lock()))
    {
        state = pool_ptr->_state.load();
        if (state >= PoolState::stop)
        {
            break;
        }

        if (_queue.empty())
        {
            if (pool_ptr->_queue.dequeue(func) || pool_ptr->workSteal(_index, func))
            {
                func();
                continue;
            }
            else if (state >= PoolState::shutdown)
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

int ThreadWorker::taskSize()
{
    return _queue.size();
}