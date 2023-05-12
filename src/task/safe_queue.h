#pragma once

#include <iostream>
#include <queue>
#include <vector>
#include <mutex>

using namespace std;

template <typename T>
class safe_queue
{
private:
    mutex _mutex;
    queue<T> _queue;

public:
    safe_queue()
    {
        cout << "task queue constructor" << endl;
    }

    ~safe_queue()
    {
        cout << "task queue destructor" << endl;
    }

    bool empty();
    bool dequeue(T &task);
    void enqueue(T task);
    int size();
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
    _queue.pop();

    return true;
}

template <typename T>
void safe_queue<T>::enqueue(T task)
{
    std::unique_lock<std::mutex> locker(_mutex);
    this->_queue.push(task);
}

template <typename T>
int safe_queue<T>::size()
{
    std::unique_lock<std::mutex> locker(_mutex);
    return _queue.size();
}