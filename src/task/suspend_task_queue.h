#include <queue>
#include "task_item.h"

using namespace std;

template <typename T>
class suspend_task_queue
{
private:
    queue<task_item<T>> queue;

public:
    suspend_task_queue(){};
    decltype(auto) empty();
    decltype(auto) enqueue(task_item<T> task);
};
