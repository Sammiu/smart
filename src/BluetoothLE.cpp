#include "BluetoothLE.hpp"

namespace extend
{

    BluetoothLE::BluetoothLE(const std::string &mac) : _connected(false), _mac(mac)
    {
        this->init();
    }

    void BluetoothLE::init()
    {
        try
        {
            _manager = BluetoothManager::get_bluetooth_manager();
        }
        catch (const std::runtime_error &e)
        {
            std::cerr << "Error while initializing libtinyb: " << e.what() << std::endl;
        }
    }

    void BluetoothLE::connec()
    {
        auto adapter = _manager->find<BluetoothAdapter>(nullptr, &ADAPTER_ADDRESS, nullptr, std::chrono::seconds(2));
        if (adapter == nullptr)
        {
            throw std::runtime_error("Adapter not found");
        }
        vector<BluetoothUUID> uuid;
        adapter->set_discovery_filter(uuid, 0, 0, TransportType::LE);

        _manager->set_default_adapter(*adapter.get());
        _manager->start_discovery();
        auto device = _manager->find<BluetoothDevice>(nullptr, &_mac, nullptr, std::chrono::seconds(10));
        _manager->stop_discovery();
        if (device == nullptr)
        {
            _devicePtr.reset(nullptr);
            throw std::runtime_error("Peripherals not found after 15 seconds");
        }
        device->enable_connected_notifications([this](BluetoothDevice &d, bool connected, void *usedata)
                                               { 
                                                cout << "enable_connected_notifications connected = "<< connected << endl;
                                                this->_connected = connected; },
                                               NULL);

        _devicePtr = std::move(device);
    }

    void BluetoothLE::disconnect()
    {
        if (_devicePtr)
        {
            _connected = false;
            _devicePtr->disconnect();
        }
    }

    bool BluetoothLE::hasConnected()
    {
        return _connected;
    }

    bool BluetoothLE::write(BluetoothGattCharacteristic *charac, const std::vector<unsigned char> &arg_value)
    {
        if (charac)
        {
            return charac->write_value(arg_value);
        }
        return false;
    }

    std::unique_ptr<BluetoothGattService> BluetoothLE::findService(BluetoothUUID &suuid)
    {
        auto sid_str = suuid.get_string();
        auto service = _devicePtr->find(&sid_str);
        if (service)
        {
            return service;
        }
        std::cout << "Failed to read peripheral service" << std::endl;
        return nullptr;
    }

    std::unique_ptr<BluetoothGattCharacteristic> BluetoothLE::findCharacteristic(BluetoothUUID &suuid, BluetoothUUID &cuuid)
    {
        auto sid_str = suuid.get_string();
        auto cid_str = cuuid.get_string();

        auto service = _devicePtr->find(&sid_str, std::chrono::seconds(3));
        if (service)
        {
            auto learnCharac = service->find(&cid_str, std::chrono::seconds(3));
            if (learnCharac)
            {
                return learnCharac;
            }
            throw std::runtime_error("Failed to read peripheral characteristic");
        }
        else
        {
            throw std::runtime_error("Failed to read peripheral service");
        }
        return nullptr;
    }
}