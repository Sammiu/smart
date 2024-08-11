#pragma once

#ifndef BLUETOOTHLE_MANAGER_HPP
#define BLUETOOTHLE_MANAGER_HPP

#include <chrono>
#include <mutex>
#include <thread>
#include <unordered_map>
#include "BluetoothLE.hpp"
#include <simplebluez/Bluez.h>
#include <simplebluez/Exceptions.h>

namespace ble
{
    using NotifyCallback = std::function<void(std::string)>;

    struct BLELinkInfo
    {
        BLELinkInfo(const std::string &macAddr, const std::string &hexSid, const std::string &hexCid)
            : mac(macAddr), suuid(hexSid), cuuid(hexCid){};

        std::string mac;
        std::string suuid;
        std::string cuuid;
    };

    struct BLEDevice
    {
        std::shared_ptr<BluetoothLE> target;
        std::chrono::time_point<std::chrono::system_clock> lastActivityTime;
    };

    class BLEManager
    {
    private:
        std::shared_ptr<SimpleBluez::Bluez> _bluez;
        std::mutex _deviceMapMutex;
        std::atomic<bool> _asyncActive;
        std::atomic<bool> _monitoring;
        std::unique_ptr<std::thread> _asyncThread;
        std::unique_ptr<std::thread> _monitorThread;
        std::unordered_map<std::string, std::mutex> _mutexMap;
        std::unordered_map<std::string, BLEDevice> _deviceMap;
        std::unordered_map<std::string, std::weak_ptr<NotifyCallback>> _notifications;

        static std::mutex initMutex;
        static BLEManager *instance;
        BLEManager();

        std::string buildCharacteristicKey(BLELinkInfo &args);
        bool connectImpl(const std::string &mac);
        void bindValueNotification(std::shared_ptr<BluetoothLE> &peripheral, const std::string &mac);
        void disconnectOldestDevice();
        void onValueChanged(const std::string &key, SimpleBluez::ByteArray new_value);
        void startMonitoring();
        void updateNotification(BLELinkInfo &args, const std::string &key, std::shared_ptr<NotifyCallback> notification);
        void runAsync();

    public:
        ~BLEManager()
        {
            _asyncActive.store(false);
            _monitoring.store(false);

            _asyncThread->join();
            _monitorThread->join();
            delete instance;
            instance = nullptr;
        }

        BLEManager(const BLEManager &) = delete;
        BLEManager &operator=(const BLEManager &) = delete;

        static BLEManager *getIns();

        bool connect(const std::string &mac);
        bool disconnect(const std::string &mac);
        void putNotification(BLELinkInfo &args, std::shared_ptr<NotifyCallback> notification);
        void clearNotification(BLELinkInfo &args);
        bool writeValue(BLELinkInfo &args, std::string &&arg_value);
        void release();
    };
}

#endif