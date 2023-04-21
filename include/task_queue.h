#pragma once

#include <queue>
#include <vector>
#include <mutex>
#include <condition_variable>
#include "task_item.h"

using namespace std;

template <typename T>
class task_queue
{
private:
    condition_variable cond_var_;
    mutex mutex_;
    priority_queue<task_item<T>, vector<task_item<T>>, greater<task_item<T>>> task_queue_;

public:
    task_queue(){};
    decltype(auto) empty() const;
    decltype(auto) try_top();
    decltype(auto) enqueue(task_item<T> &&task);
    decltype(auto) dequeue();
};
