#pragma once

#include <iostream>
#include <unistd.h>
#include <cstdint>

using namespace std;

template <typename T>
class task_item
{
private:
    T data;
    uint32_t priority;
    uint32_t state;
    uint32_t suspend_count;

public:
    task_item(T d) : data(d)
    {
        cout << "task item " << data << " constructor" << endl;
    };
    ~task_item()
    {
        cout << "task item " << data << " destructor " << endl;
    }

    bool operator<(const task_item<T> &item1)
    {
        cout << "task item operator <" << endl;
        return this->priority < item1.priority;
    };

    bool operator>(const task_item<T> &item1)
    {
        cout << "task item operator >" << endl;
        return this->priority > item1.priority;
    };

    T getData() { return data; }
};
