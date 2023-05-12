#pragma once

#include <atomic>
#include <iostream>

using namespace std;

const int max_queue_size = 1000000;

template <typename T>
struct node
{
    T data;
    std::atomic<node<T> *> next;
    node(const T &data) : data(data), next(nullptr) {}

    ~node()
    {
        if (next)
            next = nullptr;
        // cout << "free queue node " << data << " destructor" << endl;
    }
};

template <typename T>
class lock_free_queue
{
private:
    int _capacity;
    std::atomic<int> _size;
    std::atomic<node<T> *> head;
    std::atomic<node<T> *> tail;
    std::atomic<int> record{0};
    void free_all_node();

public:
    lock_free_queue() : _capacity(max_queue_size), _size(0), head(new node<T>(T())), tail(head.load())
    {
    }
    lock_free_queue(int &capacity) : _capacity(capacity), _size(0), head(new node<T>(T())), tail(head.load())
    {
    }

    ~lock_free_queue()
    {
        free_all_node();
        cout << "dequeue size " << record.load() << endl;
        cout << "task free queue destructor" << endl;
    }

    bool empty();
    bool dequeue(T &task);
    void enqueue(T task);
    int size();
    int capacity();
    void print();
};

template <typename T>
void lock_free_queue<T>::free_all_node()
{
    while (head != nullptr)
    {
        node<T> *tmp = head.load();
        head = tmp->next.load();
        delete tmp;
    }
}

template <typename T>
bool lock_free_queue<T>::empty()
{
    return _size.load(std::memory_order_relaxed) <= 0;
}

template <typename T>
bool lock_free_queue<T>::dequeue(T &data)
{
    while (true)
    {
        node<T> *first = head.load();
        node<T> *next = first->next.load();
        if (next == nullptr)
            return false;
        else
        {
            data = next->data;
            if (head.compare_exchange_weak(first, next))
            {
                delete first;
                _size.fetch_sub(1, std::memory_order_release);
                return true;
            }
        }
    }
}

template <typename T>
void lock_free_queue<T>::enqueue(T data)
{

    node<T> *new_node = new node<T>(data);
    node<T> *last;
    node<T> *next;
    do
    {
        if (_size.load(std::memory_order_relaxed) >= _capacity)
        {
            // throw exception queue fulled
            return;
        }
        last = tail.load();
        next = last->next.load();

    } while (!last->next.compare_exchange_weak(next, new_node));

    tail.compare_exchange_weak(last, new_node);
    _size.fetch_add(1, std::memory_order_release);
}

template <typename T>
int lock_free_queue<T>::size()
{
    return _size.load(std::memory_order_relaxed);
}

template <typename T>
int lock_free_queue<T>::capacity()
{
    return _capacity;
}

template <typename T>
void lock_free_queue<T>::print()
{
    int index = 0;
    node<T> *first = head.load();
    node<T> *_node = first->next.load();
    while (_node)
    {
        cout << "print lock free queue index:" << index++ << " data = " << _node->data << endl;
        _node = _node->next.load();
    }
}