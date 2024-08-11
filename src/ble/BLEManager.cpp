#include "BLEManager.hpp"

namespace ble
{
    BLEManager *BLEManager::instance = nullptr;
    std::mutex BLEManager::initMutex;

    BLEManager::BLEManager() : _bluez(std::make_shared<SimpleBluez::Bluez>()),
                               _asyncActive(true),
                               _monitoring(true)
    {
        _bluez->init();

        std::function<void()> asyncRunFunc = std::bind(&BLEManager::runAsync, this);
        _asyncThread.reset(new std::thread(asyncRunFunc));

        std::function<void()> monitorFunc = std::bind(&BLEManager::startMonitoring, this);
        _monitorThread.reset(new std::thread(monitorFunc));
    }

    BLEManager *BLEManager::getIns()
    {
        if (instance == nullptr)
        {
            std::lock_guard<std::mutex> lock(initMutex);
            if (!instance)
            {
                instance = new BLEManager();
            }
        }
        return instance;
    }

    void BLEManager::runAsync()
    {
        while (_asyncActive)
        {
            _bluez->run_async();
            std::this_thread::sleep_for(std::chrono::microseconds(50));
        }
    }

    std::string BLEManager::buildCharacteristicKey(BLELinkInfo &args)
    {
        return args.mac + "_" + args.suuid + "_" + args.cuuid;
    }

    void BLEManager::bindValueNotification(std::shared_ptr<BluetoothLE> &peripheral, const std::string &mac)
    {
        int attempt = 0;
        do
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            try
            {
                for (auto service : peripheral->getServices())
                {
                    for (auto charac : service->characteristics())
                    {
                        auto key = mac + "_" + service->uuid() + "_" + charac->uuid();
                        if (_notifications.count(key) == 0)
                        {
                            continue;
                        }
                        auto valueChangedCallback = [this, key](SimpleBluez::ByteArray new_value)
                        {
                            this->onValueChanged(key, new_value);
                        };
                        charac->set_on_value_changed(valueChangedCallback);
                    }
                }
                break;
            }
            catch (const std::exception &e)
            {
            }
        } while (attempt < 3);
    }

    void BLEManager::startMonitoring()
    {
        while (_monitoring)
        {
            std::this_thread::sleep_for(std::chrono::seconds(15));

            auto currentTime = std::chrono::system_clock::now();
            std::lock_guard<std::mutex> globalLocker(_deviceMapMutex);

            for (auto it = _deviceMap.begin(); it != _deviceMap.end();)
            {
                std::lock_guard<std::mutex> locker(_mutexMap[it->first]);

                auto &device = it->second;
                auto lastActivityTime = device.lastActivityTime;

                auto elapsedTime = std::chrono::duration_cast<std::chrono::minutes>(currentTime - lastActivityTime).count();
                if (elapsedTime >= 10)
                {
                    device.target->clearOnDisconnectedCallback();
                    device.target->disconnect();
                    it = _deviceMap.erase(it);
                }
                else
                {
                    ++it;
                }
            }
        }
    }

    void BLEManager::disconnectOldestDevice()
    {
        std::string oldestDeviceMac;
        std::chrono::time_point<std::chrono::system_clock> oldestTime = std::chrono::system_clock::now();

        for (const auto &pair : _deviceMap)
        {
            const auto &deviceInfo = pair.second;
            if (deviceInfo.lastActivityTime < oldestTime)
            {
                oldestTime = deviceInfo.lastActivityTime;
                oldestDeviceMac = pair.first;
            }
        }

        if (!oldestDeviceMac.empty())
        {
            _deviceMap[oldestDeviceMac].target->disconnect();
            _deviceMap.erase(oldestDeviceMac);
        }
    }

    bool BLEManager::connectImpl(const std::string &mac)
    {
        std::lock_guard<std::mutex> globalLocker(_deviceMapMutex);

        if (_deviceMap.count(mac) > 0)
            return true;

        if (_deviceMap.size() >= 7)
            disconnectOldestDevice();

        std::shared_ptr<BluetoothLE> peripheral = std::make_shared<BluetoothLE>(_bluez, mac);
        peripheral->connec(std::chrono::seconds(30));
        peripheral->setOnDisconnectedCallback([this, mac]
                                              {
                  std::lock_guard<std::mutex> globalLocker(_deviceMapMutex);
                  _deviceMap.erase(mac); });

        bindValueNotification(peripheral, mac);

        _deviceMap[mac] = BLEDevice();
        _deviceMap[mac].target = peripheral;
        _deviceMap[mac].lastActivityTime = std::chrono::system_clock::now();

        return true;
    }

    bool BLEManager::connect(const std::string &mac)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[mac]);
        return connectImpl(mac);
    }

    bool BLEManager::disconnect(const std::string &mac)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[mac]);
        if (_deviceMap.count(mac) > 0)
        {
            _deviceMap[mac].target->clearOnDisconnectedCallback();
            _deviceMap[mac].target->disconnect();
            _deviceMap.erase(mac);
            return true;
        }

        return false;
    }

    void BLEManager::onValueChanged(const std::string &key, SimpleBluez::ByteArray new_value)
    {
        auto cb = _notifications[key].lock();
        if (cb)
        {
            (*cb)(new_value);
        }
    }

    void BLEManager::updateNotification(BLELinkInfo &args, const std::string &key, std::shared_ptr<NotifyCallback> notification)
    {
        if (_deviceMap.count(args.mac) == 0)
            return;

        auto valueChangedCallback = [this, key](SimpleBluez::ByteArray new_value)
        {
            this->onValueChanged(key, new_value);
        };

        BLEDevice &device = _deviceMap.at(args.mac);
        if (device.target && device.target->connected())
        {
            std::shared_ptr<SimpleBluez::Characteristic> charac = device.target->findCharacteristic(args.suuid, args.cuuid);
            if (charac)
            {
                charac->set_on_value_changed(valueChangedCallback);
                charac->start_notify();
            }
            /** update device last activity time */
            device.lastActivityTime = std::chrono::system_clock::now();
        }
    }

    void BLEManager::putNotification(BLELinkInfo &args, std::shared_ptr<NotifyCallback> notification)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[args.mac]);

        auto key = buildCharacteristicKey(args);
        _notifications[key] = notification;

        updateNotification(args, key, notification);
    }

    void BLEManager::clearNotification(BLELinkInfo &args)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[args.mac]);

        auto key = buildCharacteristicKey(args);

        BLEDevice &device = _deviceMap.at(args.mac);
        if (device.target && device.target->connected())
        {
            std::shared_ptr<SimpleBluez::Characteristic> charac = device.target->findCharacteristic(args.suuid, args.cuuid);
            if (charac)
            {
                charac->clear_on_value_changed();
            }
            device.lastActivityTime = std::chrono::system_clock::now();
        }

        if (_notifications.count(key) > 0)
        {
            _notifications.erase(key);
        }
    }

    bool BLEManager::writeValue(BLELinkInfo &args, std::string &&arg_value)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[args.mac]);
        if (_deviceMap.count(args.mac) == 0)
        {
            return false;
        }

        auto charac = _deviceMap[args.mac].target->findCharacteristic(args.suuid, args.cuuid);
        if (charac == nullptr)
        {
            return false;
        }
        charac->write_command(arg_value);
        _deviceMap[args.mac].lastActivityTime = std::chrono::system_clock::now();
        return true;
    }

    void BLEManager::release()
    {
        for (const auto &pair : _deviceMap)
        {
            std::lock_guard<std::mutex> locker(_mutexMap[pair.first]);
            pair.second.target->disconnect();
        }
        _deviceMap.clear();
        _mutexMap.clear();
        _notifications.clear();
    }
}