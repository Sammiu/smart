#pragma once

#include <iostream>
#include <queue>
#include <vector>
#include <mutex>

using namespace std;

template <typename T>
class task_queue
{
private:
    bool _shutdown;
    mutex mutex_;
    priority_queue<T, vector<T>, greater<T>> task_queue_;

public:
    task_queue()
    {
        cout << "task queue constructor" << endl;
    };

    ~task_queue()
    {
        cout << "task queue destructor" << endl;
    };

    bool empty();
    bool try_top(T &task);
    void enqueue(T task);
    void dequeue();
};

template <typename T>
bool task_queue<T>::empty()
{
    std::lock_guard<std::mutex> locker(mutex_);
    return this->task_queue_.empty();
}

template <typename T>
bool task_queue<T>::try_top(T &item)
{
    std::unique_lock<std::mutex> locker(mutex_);

    if (task_queue_.empty())
    {
        return false;
    }

    item = std::move(task_queue_.top());
    task_queue_.pop();

    return true;
}

template <typename T>
void task_queue<T>::enqueue(T task)
{
    std::unique_lock<std::mutex> locker(mutex_);
    this->task_queue_.push(task);
}

template <typename T>
void task_queue<T>::dequeue()
{
    std::unique_lock<std::mutex> locker(mutex_);
    return this->task_queue_.pop();
}