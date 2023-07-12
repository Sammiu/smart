#include <iostream>
#include <chrono>
#include "ThreadPool.h"
#include "lib_sqlite/SQLiteCpp.h"

// #define _GLIBCXX_USE_CXX11_ABI = 0;

using namespace std;

void sleep(const int &seconds)
{
    // sleep for seconds
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

void sleep_for_milliseconds(const int &milliseconds)
{
    // sleep for milliseconds
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

int add(const int a, const int b)
{
    return a + b;
}

void sum(const int a, const int b)
{
    cout << "a=" << a << " b=" << b << " a+b=" << a + b << endl;
}

void print(const int a)
{
    cout << "index " << a - 1 << " =" << a << endl;
}

int main()
{
    SQLite::DataBase database("test1.db");
    // SQLite::Statement query(database, "select * from user");

    // shared_ptr<ThreadPool> pool_ptr = make_shared<ThreadPool>(2);
    // pool_ptr->init();
    // pool_ptr->commit(print, 1);
    // pool_ptr->commit(print, 2);
    // pool_ptr->commit(print, 3);

    // pool_ptr->commit(sum, 10, 20);

    // std::future<int> __future;
    // pool_ptr->commit(__future, add, 1, 2);
    // int result = __future.get();
    // cout << "result = " + result << endl;
    // cout << "执行完毕" << endl;
    // pool_ptr->shutdown();

    cout << "执行完毕" << endl;
    return 0;
}