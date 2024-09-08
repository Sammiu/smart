#pragma once

#ifndef BLUETOOTHLE_MANAGER_HPP
#define BLUETOOTHLE_MANAGER_HPP

#include <chrono>
#include <mutex>
#include <thread>
#include <unordered_map>
#include "BluetoothLE.hpp"
#include "simplebluez/Bluez.h"
#include <simplebluez/Exceptions.h>

#include "BluetoothAction.hpp"

namespace core
{
    using NotifyCallback = std::function<void(std::string)>;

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
        
        SimpleBluez::ByteArray _command;


        static std::mutex initMutex;
        static BLEManager *instance;
        BLEManager();

        std::string buildCharacteristicKey(BluetoothAction &args);
        bool connectImpl(const std::string &mac);
        void bindValueNotification(std::shared_ptr<BluetoothLE> &peripheral, const std::string &mac);
        void disconnectOldestDevice();
        void onValueChanged(const std::string &key, SimpleBluez::ByteArray new_value);
        void startMonitoring();
        void updateNotification(BluetoothAction &args, const std::string &key, std::shared_ptr<NotifyCallback> notification);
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
        void putNotification(BluetoothAction &args, std::shared_ptr<NotifyCallback> notification);
        void clearNotification(BluetoothAction &args);
        bool writeValue(BluetoothAction &args);
        void release();
    };
}

#endif