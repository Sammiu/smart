#include <iostream>

#include "AppComponent.h"
#include "UserController.hpp"
#include "CategoryController.hpp"
#include "DeviceController.hpp"
#include "FeatDefController.hpp"
#include "InfraredController.hpp"
#include "ProductController.hpp"
#include "SpaceController.hpp"
#include <oatpp/network/Server.hpp>

#include "lib_sqlite/SQLiteCpp.h"
#include "dal/Environment.hpp"
#include "mqtt/async_client.h"

#include <tinyb.hpp>
#include "BluetoothLEManager.hpp"

// #define _GLIBCXX_USE_CXX11_ABI = 0;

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

std::vector<std::reference_wrapper<NotifyCallback>> functions;

void push(NotifyCallback callback)
{
    functions.push_back(callback);
}

int main(int argc, char **argv)
{

    // std::string mac = "D1:56:24:2F:A6:9D";
    std::string mac = "FA:25:66:01:09:66";
    BluetoothLE ble(mac);
    ble.connec();
    std::this_thread::sleep_for(std::chrono::seconds(10));
    ble.disconnect();

    cout << "end" << endl;
    // std::string HEX_SID = "ffe0";
    // std::string HEX_CID = "ffe1";
    // BLEDeviceInfo info(mac, HEX_SID, HEX_CID);

    // auto a = std::bind(&callback1, std::placeholders::_1);
    // auto b = std::bind(&callback1, std::placeholders::_1);

    // BluetoothLEManager::getIns()->registerNotification(info, a);
    // BluetoothLEManager::getIns()->registerNotification(info, b);
    // BluetoothLEManager::getIns()->registerNotification(info, callback2);
    // BluetoothLEManager::getIns()->registerNotification(info, callback1);

    // BluetoothLEManager::getIns()->connect("D1:56:24:2F:A6:9D");

    dataAccess::Environment::initDataTable();

    oatpp::base::Environment::init();
    run();
    oatpp::base::Environment::destroy();

    cout << "执行完毕" << endl;
    return 0;
}