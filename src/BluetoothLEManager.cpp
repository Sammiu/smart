#include "BluetoothLEManager.hpp"
#include <algorithm>
#include <vector>

namespace extend
{
    BluetoothLEManager *BluetoothLEManager::instance = nullptr;
    std::mutex BluetoothLEManager::initMutex;

    BluetoothLEManager *BluetoothLEManager::getIns()
    {
        if (instance == nullptr)
        {
            std::lock_guard<std::mutex> lock(initMutex);
            if (!instance)
            {
                instance = new BluetoothLEManager();
            }
        }
        return instance;
    }

    std::string BluetoothLEManager::buildCharacteristicKey(BLELinkInfo &args)
    {
        return args.mac + "_" + args.suuid.get_short_string() + "_" + args.cuuid.get_short_string();
    }

    void BluetoothLEManager::disconnectOldestDevice()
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

    bool BluetoothLEManager::connectImpl(const std::string &mac)
    {
        if (_deviceMap.count(mac) > 0)
            return true;

        if (_deviceMap.size() >= 7)
            disconnectOldestDevice();

        try
        {
            std::unique_ptr<BluetoothLE> ble(new BluetoothLE(mac));
            ble->connec();

            _deviceMap[mac] = BLEDevice();
            _deviceMap[mac].target = std::move(ble);
            _deviceMap[mac].lastActivityTime = std::chrono::system_clock::now();
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }
    }

    bool BluetoothLEManager::connect(const std::string &mac)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[mac]);
        connectImpl(mac);
    }

    bool BluetoothLEManager::connectNoLock(const std::string &mac)
    {
        connectImpl(mac);
    }

    bool BluetoothLEManager::disconnect(const std::string &mac)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[mac]);
        if (_deviceMap.count(mac) > 0)
        {
            _deviceMap[mac].target->disconnect();
            _deviceMap.erase(mac);
            return true;
        }

        return false;
    }

    void BluetoothLEManager::updateValueNotification(BLELinkInfo &args, NotifyCallback notification, const std::string &key)
    {
        if (_deviceMap.count(args.mac) == 0)
            return;

        if (_characteristics.count(key) > 0 && _characteristics[key])
        {
            _characteristics[key]->enable_value_notifications(notification);
            _deviceMap[key].lastActivityTime = std::chrono::system_clock::now();
        }
        else
        {
            BLEDevice &device = _deviceMap.at(args.mac);
            if (device.target && device.target->hasConnected())
            {
                std::unique_ptr<BluetoothGattCharacteristic> charac = device.target->findCharacteristic(args.suuid, args.cuuid);
                if (charac)
                {
                    charac->enable_value_notifications(notification);
                    _characteristics[key] = std::move(charac);
                }
                /** update device last activity time */
                device.lastActivityTime = std::chrono::system_clock::now();
            }
        }
    }

    void BluetoothLEManager::registerNotification(BLELinkInfo &args, NotifyCallback notification)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[args.mac]);

        auto key = buildCharacteristicKey(args);
        _notifications[key] = notification;

        updateValueNotification(args, notification, key);
    }

    void BluetoothLEManager::unregisterNotification(BLELinkInfo &args)
    {
        std::lock_guard<std::mutex> locker(_cbMutex);

        auto key = buildCharacteristicKey(args);
        updateValueNotification(args, nullptr, key);

        if (_notifications.count(key) > 0)
        {
            _notifications.erase(key);
        }
    }

    bool BluetoothLEManager::writeValue(BLELinkInfo &args, const std::vector<unsigned char> &arg_value)
    {
        std::lock_guard<std::mutex> locker(_mutexMap[args.mac]);
        auto key = buildCharacteristicKey(args);

        if (_characteristics.count(key) > 0)
        {
            _characteristics[key]->write_value(arg_value);
        }
        else
        {
            auto result = connectNoLock(args.mac);
            if (result == false)
            {
                return false;
            }

            auto charac = _deviceMap[args.mac].target->findCharacteristic(args.suuid, args.cuuid);
            if (charac == nullptr)
            {
                return false;
            }
            charac->write_value(arg_value);
            _characteristics[key] = std::move(charac);

            /** update device last activity time */
            _deviceMap[args.mac].lastActivityTime = std::chrono::system_clock::now();
        }
        return true;
    }
}