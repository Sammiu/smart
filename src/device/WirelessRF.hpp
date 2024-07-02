#pragma once

#ifndef WIRELESS_RF_HPP
#define WIRELESS_RF_HPP

#include <atomic>
#include <functional>
#include <memory>
#include <thread>
#include "SerialPort.hpp"

using namespace std;

extern const unsigned short int PACK_SIZE;
extern const unsigned char PACK_FOOTER;
extern const unsigned char PACK_HEADER;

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
    SerialPort _serialPort;
    unsigned short int _state;
    std::shared_ptr<thread> _receiveThread;

    void asyncReceiverFunc(std::weak_ptr<ReceiverCallback> callback);

public:
    WirelessRF(std::string &portName, int baudRate) : _asyncActive(false),
                                                      _portName(portName),
                                                      _serialPort(SerialPort(portName, baudRate)),
                                                      _state(PortState::not_initialized){

                                                      };
    ~WirelessRF()
    {
        if (_receiveThread)
        {
            _asyncActive.store(false);
            _receiveThread->join();
        }
    };

    bool openPort();
    void runAsyncReceiver(std::weak_ptr<ReceiverCallback> callback);
};

#endif