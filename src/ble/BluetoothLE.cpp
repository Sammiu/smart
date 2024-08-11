#include "BluetoothLE.hpp"

namespace ble
{
    void BluetoothLE::millisecondDelay(int ms)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }

    std::shared_ptr<SimpleBluez::Adapter> BluetoothLE::getDefaultAdapter()
    {
        auto adapters = _bluez->get_adapters();

        for (auto adapter : adapters)
        {
            if (adapter->address() == ADAPTER_ADDRESS)
            {
                return adapter;
            }
        }

        throw std::runtime_error("Bluetooth adapter not found");
    }

    std::shared_ptr<SimpleBluez::Service> BluetoothLE::getService(const std::string &suuid) noexcept
    {
        std::cout << "Successfully connected, listing services." << std::endl;

        for (auto &service : _device->services())
        {
            std::cout << "Service: " << service->uuid() << std::endl;
            if (service->uuid() == suuid)
            {
                return service;
            }
        }
        std::cout << "finish listing services." << std::endl;
        return nullptr;
    }

    std::shared_ptr<SimpleBluez::Characteristic> BluetoothLE::getCharacteristic(const std::string &suuid, const std::string &cuuid) noexcept
    {
        auto service = getService(suuid);
        if (service)
        {
            for (auto &characteristic : service->characteristics())
            {
                if (characteristic->uuid() == cuuid)
                {
                    return characteristic;
                }
            }
        }
        return nullptr;
    }

    void BluetoothLE::tryConnect(const std::shared_ptr<SimpleBluez::Device> &peripheral)
    {
        for (int attempt = 0; attempt < 3; attempt++)
        {
            try
            {
                peripheral->connect();
            }
            catch (SimpleDBus::Exception::SendFailed &e)
            {
                millisecondDelay(100);
            }
        }
    }

    void BluetoothLE::connec(std::chrono::milliseconds timeout)
    {
        std::atomic<bool> scaning(true);

        std::shared_ptr<SimpleBluez::Device> peripheral = nullptr;
        SimpleBluez::Adapter::DiscoveryFilter filter;
        filter.Transport = SimpleBluez::Adapter::DiscoveryFilter::TransportType::LE;

        auto adapter = getDefaultAdapter();
        adapter->discovery_filter(filter);
        adapter->set_on_device_updated([&scaning, &peripheral, this](std::shared_ptr<SimpleBluez::Device> device)
                                       {
                                          if (device->address() == _mac && scaning)
                                          {
                                              peripheral = device;
                                              scaning.store(false);
                                          } });

        adapter->discovery_start();

        auto startTime = std::chrono::steady_clock::now();
        while (scaning)
        {
            millisecondDelay(20);

            if (timeout > std::chrono::milliseconds::zero())
            {
                auto elapsedTime = std::chrono::steady_clock::now() - startTime;
                if (elapsedTime >= timeout)
                {
                    scaning.store(false);
                    adapter->discovery_stop();
                    throw std::runtime_error("Bluetooth device connect timeout");
                }
            }
        }
        adapter->discovery_stop();

        if (!peripheral)
            throw std::runtime_error("Bluetooth device not found");

        tryConnect(peripheral);

        if (!peripheral->connected())
            throw std::runtime_error("Bluetooth device connect failed");

        _device = peripheral;
    }

    void BluetoothLE::disconnect()
    {
        if (_device)
        {
            _device->disconnect();
        }
    }

    bool BluetoothLE::connected()
    {
        return _device && _device->connected();
    }

    bool BluetoothLE::write(const std::shared_ptr<SimpleBluez::Characteristic> &charac, std::string arg_value)
    {
        if (charac)
        {
            charac->write_command(arg_value);
            return true;
        }
        return false;
    }

    std::shared_ptr<SimpleBluez::Service> BluetoothLE::findService(const std::string &suuid)
    {
        return _device->get_service(suuid);
    }

    std::shared_ptr<SimpleBluez::Characteristic> BluetoothLE::findCharacteristic(const std::string &suuid, const std::string &cuuid, std::chrono::milliseconds timeout)
    {
        std::shared_ptr<SimpleBluez::Characteristic> charac;
        if (timeout <= std::chrono::milliseconds::zero())
        {
            while (true)
            {
                charac = getCharacteristic(suuid, cuuid);
                if (charac)
                {
                    return charac;
                }
                millisecondDelay(50);
            }
        }
        else
        {
            auto startTime = std::chrono::steady_clock::now();
            while (true)
            {
                auto elapsedTime = std::chrono::steady_clock::now() - startTime;
                if (elapsedTime >= timeout) // 如果已经超时，则抛出异常
                {
                    throw std::runtime_error("Timeout while reading peripheral characteristic");
                }

                charac = _device->get_characteristic(suuid, cuuid);
                if (charac)
                {
                    return charac;
                }
                millisecondDelay(50);
            }
        }
    }

    std::vector<std::shared_ptr<SimpleBluez::Service>> BluetoothLE::getServices()
    {
        return _device->services();
    }

    void BluetoothLE::clearOnDisconnectedCallback()
    {
        if (_device)
        {
            _device->clear_on_disconnected();
        }
    }

    void BluetoothLE::setOnDisconnectedCallback(std::function<void()> callback)
    {
        if (_device)
        {
            _device->set_on_disconnected(callback);
        }
    }
}