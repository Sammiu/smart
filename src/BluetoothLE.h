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

class BluetoothLE
{
private:
    bool _isConnected;
    Characteristic *_charToUse;
    unique_ptr<BLEGATTStateMachine> _gatt_ptr;

public:
    BluetoothLE(){};
    virtual ~BluetoothLE(){};

    void connec(const string &address)
    {
        bool hasCharacteristic = false;
        BLEGATTStateMachine *gatt = new BLEGATTStateMachine();
        this->_gatt_ptr.reset(gatt);
        std::function<void(const PDUNotificationOrIndication &)> notify_cb = [&](const PDUNotificationOrIndication &n) {

        };

        std::function<void()> connected_callback = [&]()
        {
            this->_isConnected = true;
        };

        std::function<void(BLEGATTStateMachine::Disconnect)> disconnected_callback = [&](BLEGATTStateMachine::Disconnect d)
        {
            this->_isConnected = false;
            cerr << "Disconnect for reason " << BLEGATTStateMachine::get_disconnect_string(d) << endl;
        };

        std::function<void()> found_services_and_characteristic_cb = [&gatt, &notify_cb, &hasCharacteristic, this]()
        {
            for (auto &service : gatt->primary_services)
            {
                for (auto &characteristic : service.characteristics)
                {
                    if (characteristic.uuid == UUID("ffe1"))
                    {
                        _charToUse = &characteristic;
                        characteristic.cb_notify_or_indicate = notify_cb;
                        characteristic.set_notify_and_indicate(true, false);
                        hasCharacteristic = true;
                        cout << "characteristic is Transparent transmission of data" << endl;
                    }
                    else if (characteristic.uuid == UUID("ffe0"))
                    {
                        cout << "characteristic is service" << endl;
                    }
                    else if (characteristic.uuid == UUID("fff0"))
                    {
                        cout << "characteristic is search" << endl;
                    }
                }
            }
        };
        gatt->cb_connected = connected_callback;
        gatt->cb_disconnected = disconnected_callback;
        gatt->setup_standard_scan(found_services_and_characteristic_cb);
        gatt->connect_blocking(address);

        while (!hasCharacteristic)
        {
            gatt->read_and_process_next();
            this_thread::sleep_for(chrono::milliseconds(50));
        }
    };

    void write(const string &data)
    {
        if (this->_isConnected == false)
        {
            cerr << "bluetooth low energy device is not connected" << endl;
            return;
        }
        this->_charToUse->write_command(data);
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