#pragma once

#ifndef BLUETOOTH_LE_H
#define BLUETOOTH_LE_H

#include <exception>
#include <iostream>
#include <functional>
#include <map>
#include <tinyb.hpp>
#include <thread>

using namespace std;

namespace extend
{

    static std::string ADAPTER_ADDRESS = "8A:88:1B:C0:07:A0";
    using Callback = std::function<void(std::vector<unsigned char> &)>;

    class BluetoothLE
    {
    private:
        bool _connected;
        std::string _mac;

        BluetoothManager *_manager;
        unique_ptr<BluetoothDevice> _devicePtr;

        void init();

    public:
        BluetoothLE(const std::string &mac);
        virtual ~BluetoothLE()
        {
            disconnect();
        };

        BluetoothLE(const BluetoothLE &) = delete;
        BluetoothLE &operator=(const BluetoothLE &) = delete;

        BluetoothLE(BluetoothLE &&ble) = default;
        BluetoothLE &operator=(BluetoothLE &&ble) = default;

        void connec();
        void disconnect();
        bool hasConnected();
        bool write(BluetoothGattCharacteristic *charac, const std::vector<unsigned char> &arg_value);
        std::unique_ptr<BluetoothGattService> findService(BluetoothUUID &suuid);
        std::unique_ptr<BluetoothGattCharacteristic> findCharacteristic(BluetoothUUID &suuid, BluetoothUUID &cuuid);
    };
}

#endif