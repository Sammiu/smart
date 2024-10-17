#ifndef BLUETOOTH_ACTION_HPP
#define BLUETOOTH_ACTION_HPP

#include <string>

namespace core
{
    extern const std::string DEFAULT_SERVICE_UUID;
    extern const std::string DEFAULT_CHARACT_UUID;

    struct BluetoothAction
    {
        BluetoothAction() = default;
        BluetoothAction(const std::string &mac, std::string command = "")
            : macAddress(mac),
              serviceUUID(DEFAULT_SERVICE_UUID),
              characteristicUUID(DEFAULT_CHARACT_UUID),
              commandData(command) {}

        BluetoothAction(const std::string &mac, std::string &suuid, std::string cuuid, std::string command = "")
            : macAddress(mac),
              serviceUUID(suuid),
              characteristicUUID(cuuid),
              commandData(command) {}

        std::string macAddress;         // 蓝牙设备的 MAC 地址
        std::string serviceUUID;        // Service UUID (suuid)
        std::string characteristicUUID; // Characteristic UUID (cuuid)
        std::string commandData;        // 要发送的指令 (command)
    };
}

#endif
