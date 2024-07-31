#include <iostream>
#include <csignal>
#include <unistd.h>

#include "backward.hpp"
#include "AppComponent.h"
#include "UserController.hpp"
#include "CategoryController.hpp"
#include "DeviceController.hpp"
#include "FeatDefController.hpp"
#include "InfraredController.hpp"
#include "ProductController.hpp"
#include "RFrequencyController.hpp"
#include "SceneController.hpp"
#include "SpaceController.hpp"
#include <oatpp/network/Server.hpp>

#include "lib_sqlite/SQLiteCpp.h"
#include "dal/Environment.hpp"
// #include "mqtt/async_client.h"

#include "BLEManager.hpp"
#include "WirelessIR.hpp"
#include "WirelessRF.hpp"

// #define _GLIBCXX_USE_CXX11_ABI = 0;

backward::SignalHandling sh;

using namespace std;
using namespace SQLite;
using namespace dataAccess;

void run()
{
    /* Register Components in scope of run() method */
    AppComponent components;

    /* Get router component */
    OATPP_COMPONENT(std::shared_ptr<oatpp::web::server::HttpRouter>, router);

    /* Create MyController and add all of its endpoints to router */
    router->addController(std::make_shared<UserController>());
    router->addController(std::make_shared<CategoryController>());
    router->addController(std::make_shared<DeviceController>());
    router->addController(std::make_shared<FeatDefController>());
    router->addController(std::make_shared<InfraredController>());
    router->addController(std::make_shared<ProductController>());
    router->addController(std::make_shared<RFrequencyController>());
    router->addController(std::make_shared<SceneController>());
    router->addController(std::make_shared<SpaceController>());

    /* Get connection handler component */
    OATPP_COMPONENT(std::shared_ptr<oatpp::network::ConnectionHandler>, connectionHandler);

    /* Get connection provider component */
    OATPP_COMPONENT(std::shared_ptr<oatpp::network::ServerConnectionProvider>, connectionProvider);

    /* Create server which takes provided TCP connections and passes them to HTTP connection handler */
    oatpp::network::Server server(connectionProvider, connectionHandler);

    // OATPP_LOGI("MyApp", "Server running on port %s", connectionProvider->getProperty("port").getData());
    /* Run server */
    server.run();
}

// class MqttCallback : public virtual mqtt::callback
// {
// public:
//     void connection_lost(const string &cause) override
//     {
//         cout << "Connection lost: " << cause << endl;
//     }
// };

void receiveRFData(std::string data)
{
}

void exitHandler()
{
    BLEManager::getIns()->release();
}

void signalHandler(int signum)
{
    BLEManager::getIns()->release();
    exit(signum);
}

void sigsegvHandler(int signum)
{
    BLEManager::getIns()->release();
    exit(signum);
}

int main(int argc, char **argv)
{
    atexit(exitHandler);
    signal(SIGTERM, signalHandler);
    signal(SIGSEGV, sigsegvHandler);

    dataAccess::Environment::initDataTable();

    // auto callback = make_shared<ReceiverCallback>(receiveRFData);
    // std::string portName = "/dev/ttyUSB0";
    // WirelessRF wRF(portName, B9600);
    // wRF.openPort();
    // wRF.runAsyncReceiver(callback);

    oatpp::base::Environment::init();
    run();
    oatpp::base::Environment::destroy();

    cout << "执行完毕" << endl;
    return 0;
}