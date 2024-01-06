#include <iostream>

#include "src/AppComponent.h"
#include "src/BluetoothLE.h"
#include "src/controller/UserController.hpp"
#include "src/controller/CategoryController.hpp"
#include "src/controller/DeviceController.hpp"
#include "src/controller/SpaceController.hpp"
#include "oatpp-1.3.0/oatpp/oatpp/network/Server.hpp"

#include "lib_sqlite/SQLiteCpp.h"
#include "model/CategoryAttrModel.h"
#include "model/CategoryModel.h"
#include "model/CategoryServiceModel.h"
#include "model/SpaceModel.h"
#include "dal/Environment.h"

#include "mqtt/async_client.h"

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
    router->addController(std::make_shared<CategoryController>());
    router->addController(std::make_shared<DeviceController>());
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

class MqttCallback : public virtual mqtt::callback
{
public:
    void connection_lost(const string &cause) override
    {
        cout << "Connection lost: " << cause << endl;
    }
};

void connect()
{
    const string clientId = "mqtt_publisher";
    const string serverURI = "tcp://localhost:19880";

    mqtt::async_client client(serverURI, clientId);

    MqttCallback callback;
    client.set_callback(callback);

    mqtt::connect_options connOptions;
    connOptions.set_user_name("sammiu");
    connOptions.set_password("123456peng");
    connOptions.set_keep_alive_interval(20);
    connOptions.set_clean_session(true);

    mqtt::token_ptr tok_ptr = client.connect(connOptions);
    tok_ptr->wait();

    const string topic = "mqtt_test_topic";
    const string messageStr = "Hello,welcome to MQTT in the service";
    mqtt::message_ptr pubMsg = mqtt::make_message(topic, messageStr);
    pubMsg->set_qos(1);

    client.publish(pubMsg)->wait();

    while (true)
    {
        std::cout << "\nSleeping for 10 seconds..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }

    client.disconnect()->wait();
}

int main()
{
    DataAccess::Environment::initDataTable();

    oatpp::base::Environment::init();
    run();
    oatpp::base::Environment::destroy();

    // bool is_scan = false;
    // if (is_scan)
    // {
    //     BluetoothLE::scan();
    //     return 0;
    // }

    // BLEPP::log_level = BLEPP::LogLevels::Info;
    // string address = "d1:56:24:2f:a6:9d";
    // uint8_t data[4] = {0x11, 0x11, 0x33, 0x44};
    // BluetoothLE ble;
    // ble.connec(address);
    // ble.write(data);

    cout
        << "执行完毕" << endl;
    return 0;
}