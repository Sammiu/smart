#include <iostream>

#include "src/AppComponent.h"
#include "src/Bluetooth.h"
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
        Bluetooth::scan();
        return 0;
    }

    BLEPP::log_level = BLEPP::LogLevels::Debug;
    string address = "44:28:a3:63:c3:1f";
    // Bluetooth bluetoolth;
    // bluetoolth.connec(address);
    BLEGATTStateMachine gatt;

    std::function<void()> found_services_and_characteristics_cb = [&gatt]()
    {
        for (auto &service : gatt.primary_services)
            for (auto &characteristic : service.characteristics)
                if (characteristic.uuid == UUID("2a00"))
                {
                    characteristic.cb_read = [&](const PDUReadResponse &r)
                    {
                        cout << "Hello, my name is: ";
                        auto v = r.value();
                        cout << string(v.first, v.second) << ". You killed my father. repare to die." << endl;
                        gatt.close();
                    };

                    characteristic.read_request();
                    goto name_found;
                }

        cerr << "No device name found." << endl;
        gatt.close();
    name_found:;
    };

    // This is the simplest way of using a bluetooth device. If you call this
    // helper function, it will put everything in place to do a complete scan for
    // services and characteristics when you connect. If you want to save a small amount
    // of time on a connect and avoid the complete scan (you are allowed to cache this
    // information in certain cases), then you can provide your own callbacks.
    gatt.setup_standard_scan(found_services_and_characteristics_cb);

    // I think this one is reasonably clear?
    gatt.cb_disconnected = [](BLEGATTStateMachine::Disconnect d)
    {
        if (d.reason != BLEGATTStateMachine::Disconnect::ConnectionClosed)
        {
            cerr << "Disconnect for reason " << BLEGATTStateMachine::get_disconnect_string(d) << endl;
            exit(1);
        }
        else
            exit(0);
    };

    // This is how to use the blocking interface. It is very simple. You provide the main
    // loop and just hammer on the state machine struct.
    gatt.connect_blocking(address);
    for (;;)
        gatt.read_and_process_next();

    cout << "执行完毕" << endl;
    return 0;
}