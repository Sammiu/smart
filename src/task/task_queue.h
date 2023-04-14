#include <queue>
#include <mutex>

using namespace std;

template <typename T>
class task
{
private:
    mutex delay_queue_mutex_;
    mutex task_queue_mutex_;
    mutex suspend_queue_mutex_;
    queue<T> task_queue_;
    queue<T> dalay_task_queue_;
    queue<T> suspend_task_queue_;

public:
    task(){};
    decltype(auto) empty() const;
    decltype(auto) enqueue(T task);
    decltype(auto) dequeue();
};
