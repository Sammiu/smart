#include <thread>
#include <memory>
#include "thread_pool.h"
#include "thread_worker.h"
#include "lock_free_queue.h"

void thread_pool::enqueue(const int &queue_index, task_func &task)
{
    lock_free_queue<task_func> &queue = _queues.at(queue_index);
    queue.enqueue(task);
}

void thread_pool::increment_queue_size(atomic<int> &queue_size)
{
    int size = queue_size.load();
    while (!queue_size.compare_exchange_weak(size, size + 1,
                                             std::memory_order_release,
                                             std::memory_order_relaxed))
        ;
}

void thread_pool::decrement_queue_size(atomic<int> &queue_size)
{
    int size = queue_size.load();
    while (!queue_size.compare_exchange_weak(size, size - 1,
                                             std::memory_order_release,
                                             std::memory_order_relaxed))
        ;
}

void thread_pool::advanceRunState(const int &state)
{
    if (state < pool_run_state::tidying)
    {
        int old_state = _state.load();
        while (!_state.compare_exchange_weak(
            old_state,
            state,
            std::memory_order_release,
            std::memory_order_relaxed))
            ;
    }
}

void thread_pool::init()
{
    shared_ptr<thread_pool> pool_ptr = std::static_pointer_cast<thread_pool>(shared_from_this());
    for (int i = 0; i < _size; i++)
    {
        thread_worker *worker = new thread_worker(i, pool_ptr);
        this->_workers[i] = worker;
        this->_threads[i] = std::thread(std::bind(&thread_worker::run, worker));
    }
}

void thread_pool::shutdown()
{
    if (_state.load() < pool_run_state::shutdown)
    {
        advanceRunState(pool_run_state::shutdown);
        setWorkersJoinable();
    }
}

void thread_pool::shutdownNow()
{
    if (_state.load() < pool_run_state::stop)
    {
        advanceRunState(pool_run_state::stop);
        setWorkersJoinable();
    }
}

void thread_pool::setWorkersJoinable()
{
    for (int i = 0; i < _size; i++)
    {
        if (this->_threads[i].joinable())
        {
            this->_threads[i].join();
        }
    }
}
