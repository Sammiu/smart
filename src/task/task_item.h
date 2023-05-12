#pragma once

#include <iostream>
#include <unistd.h>
#include <cstdint>
#include <functional>

using namespace std;
class task_item
{
    using work_func = std::function<void()>;

public:
    work_func _func;
    uint32_t _priority;
    uint32_t _state;
    uint32_t _suspend_count;

    task_item(){};
    task_item(work_func &&func) : _func(func)
    {

        cout << "task item " << _priority << " constructor" << endl;
    };

    ~task_item()
    {
        cout << "task item " << _priority << " destructor " << endl;
    }

    bool operator()(task_item item1, task_item item2)
    {
        cout << "task item operator <" << endl;
        return item1._priority < item2._priority;
    };
};