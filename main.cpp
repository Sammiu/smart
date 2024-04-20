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

void data_callback(std::vector<unsigned char> &data)
{
    std::cout << "data_callback thread ID: " << std::this_thread::get_id() << std::endl;
    std::cout << "receive data length " << data.size() << std::endl;
    std::copy(data.begin(), data.end(), std::ostream_iterator<unsigned>(std::cout, " "));
    std::cout << std::endl;
}

int main()
{
    cout << "process starting..." << endl;

    dataAccess::Environment::initDataTable();

    oatpp::base::Environment::init();
    run();
    oatpp::base::Environment::destroy();

    cout << "执行完毕" << endl;
    return 0;
}