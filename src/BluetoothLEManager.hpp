#pragma once

#ifndef BLUETOOTHLE_MANAGER_HPP
#define BLUETOOTHLE_MANAGER_HPP

#include <chrono>
#include <mutex>
#include <thread>
#include <unordered_map>
#include "BluetoothLE.hpp"

namespace extend
{
    using NotifyCallback = std::function<void(std::vector<unsigned char> &)>;

    struct BLELinkInfo
    {
        BLELinkInfo(const std::string &macAddr, const std::string &hexSid, const std::string &hexCid)
            : mac(macAddr), suuid(hexSid), cuuid(hexCid){};

        std::string mac;
        BluetoothUUID suuid;
        BluetoothUUID cuuid;
    };

    struct BLEDevice
    {
        std::unique_ptr<BluetoothLE> target;
        std::chrono::time_point<std::chrono::system_clock> lastActivityTime;
    };

    class BluetoothLEManager
    {
    private:
        std::mutex _cbMutex;
        std::atomic<bool> _stopMonitoring;
        std::unordered_map<std::string, std::mutex> _mutexMap;
        std::unordered_map<std::string, BLEDevice> _deviceMap;
        std::unordered_map<std::string, std::unique_ptr<BluetoothGattCharacteristic>> _characteristics;
        std::unordered_map<std::string, NotifyCallback> _notifications;

        static std::mutex initMutex;
        static BluetoothLEManager *instance;
        BluetoothLEManager(){};

        std::string buildCharacteristicKey(BLELinkInfo &args);
        bool connectImpl(const std::string &mac);
        bool connectNoLock(const std::string &mac);
        void disconnectOldestDevice();
        void updateValueNotification(BLELinkInfo &args, NotifyCallback notification, const std::string &key);

    public:
        ~BluetoothLEManager()
        {
            delete instance;
            instance = nullptr;
        }

        BluetoothLEManager(const BluetoothLEManager &) = delete;
        BluetoothLEManager &operator=(const BluetoothLEManager &) = delete;

        static BluetoothLEManager *getIns();

        bool connect(const std::string &mac);
        bool disconnect(const std::string &mac);
        void registerNotification(BLELinkInfo &args, NotifyCallback notification);
        void unregisterNotification(BLELinkInfo &args);
        bool writeValue(BLELinkInfo &args, const std::vector<unsigned char> &arg_value);
    };
}

#endif