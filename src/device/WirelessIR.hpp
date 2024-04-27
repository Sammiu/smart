#pragma once

#include <iterator>
#include <iostream>
#include <thread>
#include "tinyb.hpp"
#include "BluetoothLE.hpp"
#include "Converter.hpp"

#ifndef WIRELESS_IR_HPP
#define WIRELESS_IR_HPP

using namespace extend;

namespace device
{

    extern const std::string HEX_SID;
    extern const std::string HEX_CID;
    extern const unsigned short int PACK_SIZE;
    extern const unsigned char PACK_FOOTER;
    extern const unsigned char PACK_HEADER;

    class WirelessIR
    {
    private:
        bool _learningSuccess;
        BluetoothLE _ble;
        BluetoothUUID _cuuid;
        BluetoothUUID _suuid;
        std::condition_variable _cond_var;
        std::mutex _mtx;
        std::string _learningData;
        std::unique_ptr<BluetoothGattCharacteristic> _commandCharacPtr;

        void activateLearningMode();
        void learningCommandcallback(std::vector<unsigned char> &data);

    public:
        WirelessIR(const std::string &mac);
        ~WirelessIR(){};

        std::string getLearningCmd();
        bool debugCommand(const std::string &command);
    };
}

#endif