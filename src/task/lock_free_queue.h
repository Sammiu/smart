#pragma once

#include <atomic>
#include <iostream>

template <typename T>
class node
{
public:
    node(const T &data) : data(data), next(nullptr) {}

    T data;
    node<T> *next;
};

template <typename T>
class lock_free_queue
{
private:
    node<T> *_head;
    node<T> *_tail;
    std::atomic<int> _size;

public:
    lock_free_queue();
    void enqueue(T data);
    bool dequeue(T &data);
    bool empty(void);
    int size();
};

template <typename T>
lock_free_queue<T>::lock_free_queue()
    : _head(new node<T>(T())),
      _tail(_head),
      _size(0)
{
}

template <typename T>
void lock_free_queue<T>::enqueue(T data)
{
    auto new_node = new node<T>(data);

    while (!__sync_bool_compare_and_swap(&_tail->next, NULL, new_node))
        ;

    __sync_bool_compare_and_swap(&_tail, _tail, new_node);

    _size.fetch_add(1);
}

template <typename T>
bool lock_free_queue<T>::dequeue(T &data)
{

    node<T> *p;
    do
    {
        // 获取第一个节点快照
        p = _head->next;
        if (!p)
        {
            return false;
        }
    } while (!__sync_bool_compare_and_swap(&_head->next, p, p->next));

    _size.fetch_sub(1);
    data = p->data;
    delete p;

    return true;
}

template <typename T>
bool lock_free_queue<T>::empty()
{
    return _size.load(std::memory_order_relaxed) == 0;
}

template <typename T>
int lock_free_queue<T>::size()
{
    return _size.load(std::memory_order_relaxed);
}