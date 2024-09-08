#pragma once

#ifndef WIRELESS_RF_HPP
#define WIRELESS_RF_HPP

#include <atomic>
#include <functional>
#include <memory>
#include <thread>

#include "Converter.hpp"
#include "SerialPort.hpp"

extern const unsigned short int PACK_SIZE;
extern const char PACK_FOOTER;
extern const char PACK_HEADER;

using ReceiverCallback = std::function<void(std::string)>;

enum PortState
{
    not_initialized = -1,
    open_normal = 1,
    open_error = 2
};

class WirelessRF
{
private:
    std::atomic<bool> _asyncActive;
    std::string _portName;
    core::SerialPort _serialPort;
    std::atomic<unsigned short int> _state;
    std::shared_ptr<std::thread> _receiveThread;

    void asyncReceiverFunc(std::weak_ptr<ReceiverCallback> callback);

public:
    WirelessRF(std::string &portName, int &baudRate) : _asyncActive(false),
                                                       _portName(portName),
                                                       _serialPort(core::SerialPort(portName, baudRate)),
                                                       _state(PortState::not_initialized) {
                                                       };
    ~WirelessRF()
    {
        terminate();
    };

    bool openPort();
    void terminate();
    void runAsyncReceiver(std::weak_ptr<ReceiverCallback> callback);
};

#endif