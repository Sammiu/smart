#include <iostream>
#include <chrono>
#include <memory>
#include <unordered_map>
#include <vector>
#include "ThreadPool.h"
#include "lib_sqlite/SQLiteCpp.h"
#include "daccess/Space.h"
#include "daccess/Category.h"
#include "model/CategoryAttrModel.h"
#include "model/CategoryModel.h"
#include "model/CategoryServiceModel.h"
#include "model/SpaceModel.h"

// #define _GLIBCXX_USE_CXX11_ABI = 0;

using namespace std;
using namespace DataAccess;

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

CategoryServiceModel createService(int &&id, int &&categoryId, string name, int &&permission)
{
    CategoryServiceModel cservice;
    cservice.id = id;
    cservice.categoryId = categoryId;
    cservice.name = name;
    cservice.permission = permission;
    return cservice;
}

void createServices()
{
    vector<CategoryServiceModel> services;

    for (int i = 0; i < 3; i++)
    {
        CategoryServiceModel cservice = createService(i + 1, 1, "哈哈", 1);
        services.push_back(cservice);
    }
}

int main()
{
    SQLite::DataBase database("test1.db");
    Category category(database);
    category.createTable();

    std::unordered_map<int, CategoryAttrModel *> attr_map;
    // CategoryAttrModel *attr_ptr = attr_map[key];

    // CategoryModel model;
    // model.name = "音乐";
    // model.protocol = 1;
    // model.services = func2();

    // category.insertData(model);

    // vector<shared_ptr<CategoryModel>> categorys = category.getData();
    // CategoryServiceModel service = nullptr;
    // CategoryServiceModel service = createService();

    // createServices();
    // auto services = createServices();

    cout << "测试数据库完毕" << endl;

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