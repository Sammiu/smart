#include <unistd.h>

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
    taskitem(/* args */);
    ~taskitem();
};
