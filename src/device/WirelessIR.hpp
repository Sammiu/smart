#pragma once

#include <iterator>
#include <iostream>
#include <thread>
#include <condition_variable>
#include "BLEManager.hpp"
#include "Converter.hpp"

#ifndef WIRELESS_IR_HPP
#define WIRELESS_IR_HPP

using namespace ble;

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
        std::string _mac;
        std::condition_variable _cond_var;
        std::mutex _mtx;
        std::string _learningData;

        void activateLearningMode();
        void learningCommandcallback(std::string command);

    public:
        WirelessIR(const std::string &mac);
        ~WirelessIR(){};

        std::string getLearningCmd();
        bool debugCommand(const std::string &command);
    };
}

#endif