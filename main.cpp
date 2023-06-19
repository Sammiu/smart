#include <iostream>
#include <chrono>
#include "thread_pool.h"
#include "SQLiteCpp.h"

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

int callback(void *data, int args_num, char **argv, char **argc)
{
    int sum = 0;
}

int main()
{
    SQLite::DataBase database("test1.db");
    SQLite::Statement query(database, "select * from user");
    return 0;
}