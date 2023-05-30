#pragma once

#include <iostream>
#include <thread>
#include <vector>
#include "safe_queue.h"
#include "lock_free_queue.h"

using namespace std;

class pool : public enable_shared_from_this<pool>
{
private:
    class worker
    {
    private:
        weak_ptr<pool> _pool;
        mutex _mtx;
        condition_variable _condi_var;
        std::atomic<int> read_count{0};

    public:
        worker(weak_ptr<pool> p) : _pool(p) {}
        ~worker()
        {

            cout << "read size " << read_count.load() << endl;
        };

        void notify_all()
        {
            _condi_var.notify_all();
        }

        void notify_one()
        {
            _condi_var.notify_one();
        }

        void run()
        {
            int res;
            task_func func;
            shared_ptr<pool> pool_ptr = _pool.lock();
            auto &queue = pool_ptr->_queue;

            while (!pool_ptr->_shutdown)
            {
                if (pool_ptr->_queue.dequeue(res))
                {
                    read_count.fetch_add(1);
                }
            }
        }
    };

public:
    friend class worker;

private:
    int _size;
    vector<thread> _threads;
    vector<worker *> _workers;
    lock_free_queue<int> _queue;
    bool _shutdown;

public:
    pool(int &&poolSize) : _size(poolSize < 1 ? 1 : poolSize),
                           _threads(vector<thread>(poolSize)),
                           _workers(vector<worker *>(poolSize))
    {
    }

    ~pool()
    {
        for (auto *w : _workers)
        {
            if (w)
            {
                delete w;
                w = nullptr;
            }
        }
    };

    bool enqueue(int &data)
    {

        if (_queue.enqueue(data))
        {
            wakeup_all_worker();
            return true;
        }
        return false;
    }

    void init()
    {
        shared_ptr<pool> pool_ptr = shared_from_this();
        for (int i = 0; i < _size; i++)
        {
            worker *w = new worker(pool_ptr);
            this->_workers[i] = w;
            this->_threads[i] = std::thread(std::bind(&worker::run, w));
        }
    }

    void set_workers_joinable()
    {
        for (int i = 0; i < _size; i++)
        {
            if (this->_threads[i].joinable())
            {
                this->_threads[i].join();
            }
        }
    }

    void joinable()
    {
        wakeup_all_worker();
        set_workers_joinable();
    }

    void shutdown()
    {
        _shutdown = true;
        set_workers_joinable();
        wakeup_all_worker();
    }

    void wakeup_all_worker()
    {
        for (auto *w : _workers)
        {
            w->notify_all();
        }
    }
};
