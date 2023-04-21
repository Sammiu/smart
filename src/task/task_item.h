#pragma once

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
    task_item(){};
    bool operator<(const task_item<T> &item1) { return this->priority < item1.priority; };
    bool operator>(const task_item<T> &item1) { return this->priority > item1.priority; };
};
