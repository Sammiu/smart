#include <iostream>

#include "src/AppComponent.h"
#include "src/BluetoothLE.h"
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
    // oatpp::base::Environment::init();
    // run();
    // oatpp::base::Environment::destroy();

    bool is_scan = false;
    if (is_scan)
    {
        BluetoothLE::scan();
        return 0;
    }

    BLEPP::log_level = BLEPP::LogLevels::Info;
    string address = "d1:56:24:2f:a6:9d";
    BluetoothLE ble;
    ble.connec(address);

    cout << "执行完毕" << endl;
    return 0;
}