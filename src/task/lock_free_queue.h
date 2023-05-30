#pragma once

#include <atomic>
#include <iostream>

const int max_queue_size = 5000;
template <typename T>
class lock_free_queue
{
private:
    struct node
    {
        node() {}
        node(T &data) : data(data), next(nullptr) {}
        ~node() {}

        T data;
        std ::atomic<node *> next;
    };

    std::atomic<node *> _head;
    std::atomic<node *> _tail;
    std::atomic<int> _size;
    int _capacity;

public:
    lock_free_queue();
    lock_free_queue(int &&capacity);
    ~lock_free_queue();
    bool enqueue(T &data);
    bool dequeue(T &data);
    bool empty(void);
    int size() const;
    int capacity() const;
};

template <typename T>
lock_free_queue<T>::lock_free_queue()
    : _head(new node()),
      _tail(_head.load()),
      _capacity(max_queue_size)
{
}

template <typename T>
lock_free_queue<T>::lock_free_queue(int &&capacity)
    : _head(new node(T())),
      _tail(_head.load()),
      _capacity(capacity)
{
}

template <typename T>
lock_free_queue<T>::~lock_free_queue()
{
    // node<T> *cursor;
    // do
    // {
    //     cursor = _head.load(std::memory_order_relaxed);
    //     if (!cursor)
    //     {
    //         return;
    //     }

    // } while (!_head.compare_exchange_weak(
    //     cursor,
    //     cursor->next.load(std::memory_order_relaxed),
    //     std::memory_order_release,
    //     std::memory_order_relaxed));

    // delete cursor;
}

template <typename T>
bool lock_free_queue<T>::enqueue(T &data)
{
    if (size() >= _capacity)
    {
        return false;
    }

    node *new_node = new node(data);
    node *last_node = _tail.load();

    while (!_tail.compare_exchange_weak(last_node, new_node))
        ;

    node *next = last_node->next;

    last_node->next.compare_exchange_weak(next, new_node);

    _size.fetch_add(1);

    return true;
}

template <typename T>
bool lock_free_queue<T>::dequeue(T &data)
{
    for (;;)
    {
        node *tail_node = _tail;
        node *head_node = _head;
        node *head_next_node = _head.load()->next;
        if (!head_next_node)
        {
            return false;
        }

        if (_head == _tail)
        {
            _tail.compare_exchange_weak(tail_node, head_next_node);
            continue;
        }

        if (_head.compare_exchange_weak(head_node, head_next_node))
        {
            data = std::move(head_node->data);
            delete head_node;
            break;
        }
    }

    _size.fetch_sub(1);

    return true;
}

template <typename T>
bool lock_free_queue<T>::empty()
{
    return _head.load() == nullptr;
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