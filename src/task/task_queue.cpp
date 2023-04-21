#include "task_item.h"
#include "task_queue.h"

template <typename T>
decltype(auto) task_queue<T>::empty() const
{
}

template <typename T>
decltype(auto) task_queue<T>::enqueue(task_item<T> &&task)
{
}

template <typename T>
decltype(auto) task_queue<T>::dequeue()
{
}

template <typename T>
decltype(auto) task_queue<T>::try_top()
{
}