#pragma once

#include <atomic>
#include <iostream>

const int max_queue_size = 50000;

template <typename T>
class node
{
public:
    node() {}
    node(T &data) : data(data), next(nullptr) {}
    ~node()
    {
        std::cout << "node destructor" << std::endl;
    }

    T data;
    std::atomic<node<T> *> next;
};

template <typename T>
class lock_free_queue
{
private:
    std::atomic<node<T> *> _head;
    std::atomic<node<T> *> _tail;
    std::atomic<int> _size;
    int _capacity;

public:
    lock_free_queue();
    lock_free_queue(int &&capacity);
    ~lock_free_queue();
    void enqueue(T &data);
    bool dequeue(T &data);
    bool empty(void);
    int size() const;
    int capacity() const;
};

template <typename T>
lock_free_queue<T>::lock_free_queue()
    : _head(new node<T>()),
      _tail(_head.load()),
      _size(0),
      _capacity(max_queue_size)
{
}

template <typename T>
lock_free_queue<T>::lock_free_queue(int &&capacity)
    : _head(new node<T>(T())),
      _tail(_head.load()),
      _size(0),
      _capacity(capacity)
{
}

template <typename T>
lock_free_queue<T>::~lock_free_queue()
{
    node<T> *cursor;
    do
    {
        cursor = _head.load(std::memory_order_relaxed);
        if (!cursor)
        {
            return;
        }

    } while (!_head.compare_exchange_weak(
        cursor,
        cursor->next.load(std::memory_order_relaxed),
        std::memory_order_release,
        std::memory_order_relaxed));

    delete cursor;
}

template <typename T>
void lock_free_queue<T>::enqueue(T &data)
{
    node<T> *new_node = new node<T>(data);
    node<T> *last_node = _tail.load(std::memory_order_acquire);

    while (!_tail.compare_exchange_weak(
        last_node,
        new_node,
        std::memory_order_release,
        std::memory_order_relaxed))
        ;

    node<T> *next = last_node->next;

    last_node->next.compare_exchange_weak(next, new_node);

    _size.fetch_add(1);
}

template <typename T>
bool lock_free_queue<T>::dequeue(T &data)
{

    node<T> *cursor;
    do
    {
        cursor = _head.load(std::memory_order_relaxed)->next;
        if (!cursor)
        {
            while (!_tail.compare_exchange_weak(
                cursor,
                _head.load(),
                std::memory_order_release,
                std::memory_order_relaxed))
                ;

            return false;
        }

    } while (!_head.load()->next.compare_exchange_weak(
        cursor,
        cursor->next.load(std::memory_order_relaxed),
        std::memory_order_release,
        std::memory_order_relaxed));

    data = std::move(cursor->data);
    delete cursor;
    cursor = cursor->next.load();
    cursor = nullptr;

    _size.fetch_sub(1);

    return true;
}

template <typename T>
bool lock_free_queue<T>::empty()
{
    return _size.load(std::memory_order_relaxed) == 0;
}

template <typename T>
int lock_free_queue<T>::size() const
{
    return _size.load(std::memory_order_relaxed);
}

template <typename T>
int lock_free_queue<T>::capacity() const
{
    return _capacity;
}