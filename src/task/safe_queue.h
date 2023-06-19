#pragma once

#include <iostream>
#include <deque>
#include <vector>
#include <mutex>

using namespace std;

template <typename T>
class safe_queue
{
private:
    size_t _capacity;
    mutex _mutex;
    deque<T> _queue;

public:
    safe_queue() : _capacity(1000000) {}
    safe_queue(size_t &&capacity) : _capacity(capacity)
    {
        cout << "task queue constructor" << endl;
    }

    ~safe_queue()
    {
        cout << "task queue destructor" << endl;
    }

    bool empty();
    bool dequeue(T &task);
    bool enqueue(T &task);
    bool pop_back(T &task);
    size_t size();
    size_t capacity();
};

template <typename T>
bool safe_queue<T>::empty()
{
    std::lock_guard<std::mutex> locker(_mutex);
    return this->_queue.empty();
}

template <typename T>
bool safe_queue<T>::dequeue(T &item)
{
    std::unique_lock<std::mutex> locker(_mutex);

    if (_queue.empty())
    {
        return false;
    }

    item = std::move(_queue.front());
    _queue.pop_front();

    return true;
}

template <typename T>
bool safe_queue<T>::enqueue(T &task)
{
    {
        std::unique_lock<std::mutex> locker(_mutex);
        if (_queue.size() >= _capacity)
        {
            return false;
        }
        this->_queue.push_back(task);
    }
    return true;
}

template <typename T>
bool safe_queue<T>::pop_back(T &task)
{

    std::unique_lock<std::mutex> locker(_mutex);
    if (_queue.empty())
    {
        return false;
    }
    task = std::move(_queue.back());
    _queue.pop_back();
    return true;
}

template <typename T>
size_t safe_queue<T>::size()
{
    std::unique_lock<std::mutex> locker(_mutex);
    return _queue.size();
}

template <typename T>
size_t safe_queue<T>::capacity()
{
    return _capacity;
}