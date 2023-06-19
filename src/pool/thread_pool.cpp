#include <thread>
#include <memory>
#include "thread_pool.h"
#include "thread_worker.h"
#include "lock_free_queue.h"

void thread_pool::advance_run_state(const int &state)
{
    int old_state = _state.load();
    if (state <= old_state)
        return;

    while (!_state.compare_exchange_weak(
        old_state,
        state,
        std::memory_order_release,
        std::memory_order_relaxed))
        ;
}

void thread_pool::set_workers_joinable()
{
    for (size_t i = 0; i < _size; i++)
    {
        if (this->_threads[i].joinable())
        {
            this->_threads[i].join();
        }
    }
}

int thread_pool::schedule_id()
{
    if (_order == enqueue_policy_order::polling)
    {
        int currIndex = _polling.load(std::memory_order_relaxed);
        while (!_polling.compare_exchange_weak(currIndex, (currIndex + 1) % _size,
                                               std::memory_order_release,
                                               std::memory_order_relaxed))
            ;
        return currIndex;
    }
    else
    {
        int index = 0;
        for (size_t i = 0; i < _size - 1; i++)
            if (_workers[i]->task_size() < _workers[i + 1]->task_size())
                index = i;

        return index;
    }
}

void thread_pool::wakeup_all_worker()
{
    for (auto *worker : _workers)
    {
        worker->notify_all();
    }
}

void thread_pool::init()
{
    shared_ptr<thread_pool> pool_ptr = shared_from_this();
    for (size_t i = 0; i < _size; i++)
    {
        thread_worker *worker = new thread_worker(i, pool_ptr);
        this->_workers[i] = worker;
        this->_threads[i] = std::thread(std::bind(&thread_worker::run, worker));
    }
}

void thread_pool::shutdown()
{
    if (_state.load() < pool_state::shutdown)
    {
        advance_run_state(pool_state::shutdown);
        wakeup_all_worker();
        set_workers_joinable();
    }
}

void thread_pool::shutdownNow()
{
    if (_state.load() < pool_state::stop)
    {
        advance_run_state(pool_state::stop);
        wakeup_all_worker();
        set_workers_joinable();
    }
}

bool thread_pool::work_steal(const int &thread_index, task_func &task)
{
    if (_state.load(std::memory_order_relaxed) > pool_state::shutdown)
    {
        return false;
    }

    int range = MAX_TASK_STEAL_RANGE % _size;

    for (int i = 0; i < range; i++)
    {
        int currentIndex = (range + thread_index + 1) % _size;
        auto *worker = _workers.at(currentIndex);
        if (worker && worker->try_steal(task))
        {
            return true;
        }
    }

    return false;
}