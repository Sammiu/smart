#ifndef BLUETOOTH_LE_H
#define BLUETOOTH_LE_H

#include <exception>
#include <iostream>
#include <functional>
#include <map>
#include <thread>

#include <simplebluez/Bluez.h>
#include <simplebluez/Exceptions.h>

namespace core
{

    static std::string ADAPTER_ADDRESS = "8A:88:1B:C0:07:A0";

    class BluetoothLE
    {
    private:
        std::shared_ptr<SimpleBluez::Bluez> _bluez;
        std::shared_ptr<SimpleBluez::Device> _device;
        std::string _mac;

        void millisecondDelay(int ms);
        std::shared_ptr<SimpleBluez::Adapter> getDefaultAdapter();
        std::shared_ptr<SimpleBluez::Service> getService(const std::string &suuid) noexcept;
        std::shared_ptr<SimpleBluez::Characteristic> getCharacteristic(const std::string &suuid, const std::string &cuuid) noexcept;
        void tryConnect(const std::shared_ptr<SimpleBluez::Device> &peripheral);

    public:
        BluetoothLE(std::shared_ptr<SimpleBluez::Bluez> &bluez, const std::string &mac) : _bluez(bluez), _mac(mac) {};

        virtual ~BluetoothLE()
        {
            disconnect();
        };

        void connec(std::chrono::milliseconds timeout = std::chrono::milliseconds::zero()) noexcept(false);
        void disconnect();
        bool connected();
        bool write(const std::shared_ptr<SimpleBluez::Characteristic> &charac, std::string arg_value);
        std::shared_ptr<SimpleBluez::Service> findService(const std::string &suuid);
        std::shared_ptr<SimpleBluez::Characteristic> findCharacteristic(const std::string &suuid, const std::string &cuuid,
                                                                        std::chrono::milliseconds timeout = std::chrono::milliseconds::zero());
        std::vector<std::shared_ptr<SimpleBluez::Service>> getServices();
        void clearOnDisconnectedCallback();
        void setOnDisconnectedCallback(std::function<void()> callback);
    };
}

#endif