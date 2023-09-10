#include <iostream>

#include "src/AppComponent.h"
#include "src/controller/UserController.hpp"
#include "oatpp-1.3.0/oatpp/oatpp/network/Server.hpp"

#include "lib_sqlite/SQLiteCpp.h"
#include "daccess/Space.h"
#include "daccess/Category.h"
#include "model/CategoryAttrModel.h"
#include "model/CategoryModel.h"
#include "model/CategoryServiceModel.h"
#include "model/SpaceModel.h"

// #define _GLIBCXX_USE_CXX11_ABI = 0;

using namespace std;
using namespace SQLite;
using namespace DataAccess;

void run()
{
    /* Register Components in scope of run() method */
    AppComponent components;

    /* Get router component */
    OATPP_COMPONENT(std::shared_ptr<oatpp::web::server::HttpRouter>, router);

    /* Create MyController and add all of its endpoints to router */
    router->addController(std::make_shared<UserController>());

    /* Get connection handler component */
    OATPP_COMPONENT(std::shared_ptr<oatpp::network::ConnectionHandler>, connectionHandler);

    /* Get connection provider component */
    OATPP_COMPONENT(std::shared_ptr<oatpp::network::ServerConnectionProvider>, connectionProvider);

    /* Create server which takes provided TCP connections and passes them to HTTP connection handler */
    oatpp::network::Server server(connectionProvider, connectionHandler);

    /* Run server */
    server.run();
}

int main()
{
    oatpp::base::Environment::init();

    run();

    oatpp::base::Environment::destroy();
    SQLite::DataBase database("test1.db");
    Category category(database);
    category.createTable();

    // std::unordered_map<int, CategoryAttrModel *> attr_map;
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