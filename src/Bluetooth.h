#pragma once

#include <iostream>
#include <functional>
#include <thread>
#include <chrono>
#include <blepp/logging.h>
#include <blepp/pretty_printers.h>
#include <blepp/blestatemachine.h> //for UUID. FIXME mofo
#include <blepp/lescan.h>

using namespace std;
using namespace BLEPP;

class Bluetooth
{
private:
    BLEGATTStateMachine _gatt;

public:
    Bluetooth() : _gatt(BLEGATTStateMachine()){};
    virtual ~Bluetooth(){};

    void init()
    {
    }

    void connec(const string &address)
    {
        std::function<void(const PDUNotificationOrIndication &)> notify_callback = [&](const PDUNotificationOrIndication &n) {
        };

        bool is_connected = false;
        BLEGATTStateMachine gatt;
        std::function<void()> connected_cb = [&gatt, &is_connected]()
        {
            is_connected = true;
            cerr << "connected\n ";
            gatt.read_primary_services();
            cerr << "service discovery called.\n ";
        };
        std::function<void()> services_read_cb = [&gatt]()
        {
            cerr << "service discovered\n ";
            gatt.find_all_characteristics();
        };
        std::function<void()> find_characteristics_cb = [&gatt]()
        {
            cerr << "char discovered\n ";
            gatt.get_client_characteristic_configuration();
        };
        std::function<void()> cb_get_client_characteristic_configuration = [&gatt]()
        {
            cerr << "char discovered ";
            for (auto &service : gatt.primary_services)
            {
                cerr << "Found service, type: " << service.uuid.type;
                for (auto &characteristic : service.characteristics)
                {
                    cerr << "Found characteristic, type: " << service.uuid.type;
                }
            }
        };

        gatt.cb_connected = connected_cb;
        gatt.cb_services_read = services_read_cb;
        gatt.cb_find_characteristics = find_characteristics_cb;
        gatt.cb_get_client_characteristic_configuration = cb_get_client_characteristic_configuration;
        // gatt.cb_notify_or_indicate  = notify_callback;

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
        gatt.connect_blocking(address);

        while (!is_connected);
        
        for (;;)
            gatt.read_and_process_next();
        // this_thread::sleep_for(seconds(20));
    };

    void send(const string &message)
    {
        const uint16_t handle = 0xa1a5;
        const uint8_t buffer[2] = {0xa1, 0xaa};
        this->_gatt.send_write_command(handle, buffer, 2);
    }

    void message()
    {
    }

    void disconnect()
    {
    }

    static void scan()
    {
        // cmd_lescan();
        BLEPP::log_level = BLEPP::LogLevels::Info;
        BLEPP::HCIScanner scanner;
        while (1)
        {
            std::vector<BLEPP::AdvertisingResponse> ads = scanner.get_advertisements();

            for (const auto &ad : ads)
            {
       
                cout << "Found device: " << ad.address << " ";

                // if (ad.type == LeAdvertisingEventType::ADV_IND)
                //     cout << "Connectable undirected" << endl;
                // else if (ad.type == LeAdvertisingEventType::ADV_DIRECT_IND)
                //     cout << "Connectable directed" << endl;
                // else if (ad.type == LeAdvertisingEventType::ADV_SCAN_IND)
                //     cout << "Scannable " << endl;
                // else if (ad.type == LeAdvertisingEventType::ADV_NONCONN_IND)
                //     cout << "Non connectable" << endl;
                // else
                //     cout << "Scan response" << endl;
                for (const auto &uuid : ad.UUIDs)
                    cout << "  Service: " << to_str(uuid) << endl;
                if (ad.local_name)
                    cout << "  Name: " << ad.local_name->name << endl;
                if (ad.rssi == 127)
                    cout << "  RSSI: unavailable" << endl;
                else if (ad.rssi <= 20)
                    cout << "  RSSI = " << (int)ad.rssi << " dBm" << endl;
                else
                    cout << "  RSSI = " << to_hex((uint8_t)ad.rssi) << " unknown" << endl;
            }
        }
    }
};