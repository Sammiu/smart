#include <thread>
#include <memory>
#include "ThreadPool.h"
#include "ThreadWorker.h"

void ThreadPool::advanceRunState(const PoolState &state)
{
    PoolState old_state = _state.load();
    if (state <= old_state)
        return;

    while (!_state.compare_exchange_weak(
        old_state,
        state,
        std::memory_order_release,
        std::memory_order_relaxed))
        ;
}

void ThreadPool::setWorkersJoinable()
{
    for (size_t i = 0; i < _size; i++)
    {
        if (this->_threads[i].joinable())
        {
            this->_threads[i].join();
        }
    }
}

int ThreadPool::scheduleId()
{
    if (_order == EnqueuePolicyOrder::polling)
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
            if (_workers[i]->taskSize() < _workers[i + 1]->taskSize())
                index = i;

        return index;
    }
}

void ThreadPool::wakeupAllWorker()
{
    for (auto *worker : _workers)
    {
        worker->notifyAll();
    }
}

void ThreadPool::init()
{
    std::shared_ptr<ThreadPool> pool_ptr = shared_from_this();
    for (size_t i = 0; i < _size; i++)
    {
        ThreadWorker *worker = new ThreadWorker(i, pool_ptr);
        this->_workers[i] = worker;
        this->_threads[i] = std::thread(std::bind(&ThreadWorker::run, worker));
    }
}

void ThreadPool::shutdown()
{
    if (_state.load() < PoolState::shutdown)
    {
        advanceRunState(PoolState::shutdown);
        wakeupAllWorker();
        setWorkersJoinable();
    }
}

void ThreadPool::shutdownNow()
{
    if (_state.load() < PoolState::stop)
    {
        advanceRunState(PoolState::stop);
        wakeupAllWorker();
        setWorkersJoinable();
    }
}

bool ThreadPool::workSteal(const int &thread_index, task_func &task)
{
    if (_state.load(std::memory_order_relaxed) > PoolState::shutdown)
    {
        return false;
    }

    int range = MAX_TASK_STEAL_RANGE % _size;

    for (int i = 0; i < range; i++)
    {
        int currentIndex = (range + thread_index + 1) % _size;
        auto *worker = _workers.at(currentIndex);
        if (worker && worker->trySteal(task))
        {
            return true;
        }
    }

    return false;
}