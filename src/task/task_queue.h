#pragma once

#include <iostream>
#include <queue>
#include <vector>
#include <mutex>
#include <condition_variable>

using namespace std;

template <typename T>
class task_queue
{
private:
    condition_variable cond_var_;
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

    bool empty() const;
    T try_top();
    void enqueue(T task);
    void dequeue();
};

template <typename T>
bool task_queue<T>::empty() const
{
    std::unique_lock<std::mutex> locker(mutex_);
    return this->task_queue_.empty();
}

template <typename T>
T task_queue<T>::try_top()
{
    std::unique_lock<std::mutex> locker;
    if (task_queue_.empty())
    {
        cond_var_.wait(locker);
    }
    auto item = task_queue_.top();
    task_queue_.pop();

    cout << "task queue size = " << task_queue_.size() << endl;

    return item;
}

template <typename T>
void task_queue<T>::enqueue(T task)
{
    {
        std::unique_lock<std::mutex> locker(mutex_);
        this->task_queue_.push(task);
    }
    cond_var_.notify_one();
}

template <typename T>
void task_queue<T>::dequeue()
{
    std::unique_lock<std::mutex> locker(mutex_);
    return this->task_queue_.pop();
}