#pragma once

#ifndef BLUETOOTH_LE_H
#define BLUETOOTH_LE_H

#include <exception>
#include <iostream>
#include <functional>
#include <map>
#include <thread>

#include <simplebluez/Bluez.h>
#include <simplebluez/Exceptions.h>

using namespace std;
using namespace SimpleBluez;

namespace ble
{

    static std::string ADAPTER_ADDRESS = "8A:88:1B:C0:07:A0";

    class BluetoothLE
    {
    private:
        std::shared_ptr<Bluez> _bluez;
        shared_ptr<Device> _device;
        string _mac;

        void millisecondDelay(int ms);
        std::shared_ptr<Adapter> getDefaultAdapter();
        std::shared_ptr<Service> getService(const string &suuid) noexcept;
        std::shared_ptr<Characteristic> getCharacteristic(const string &suuid, const string &cuuid) noexcept;
        void tryConnect(const std::shared_ptr<Device> &peripheral);

    public:
        BluetoothLE(std::shared_ptr<Bluez> &bluez, const std::string &mac) : _bluez(bluez), _mac(mac){};

        virtual ~BluetoothLE()
        {
            disconnect();
        };

        void connec(std::chrono::milliseconds timeout = std::chrono::milliseconds::zero());
        void disconnect();
        bool connected();
        bool write(const std::shared_ptr<Characteristic> &charac, string arg_value);
        std::shared_ptr<Service> findService(const string &suuid);
        std::shared_ptr<Characteristic> findCharacteristic(const string &suuid, const string &cuuid,
                                                           std::chrono::milliseconds timeout = std::chrono::milliseconds::zero());
        std::vector<std::shared_ptr<Service>> getServices();
        void clearOnDisconnectedCallback();
        void setOnDisconnectedCallback(std::function<void()> callback);
    };
}

#endif