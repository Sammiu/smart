#include "WirelessRF.hpp"

const unsigned short int PACK_SIZE = 7;
const unsigned char PACK_FOOTER = 0xfd;
const unsigned char PACK_HEADER = 0xdf;

bool WirelessRF::openPort()
{
    if (_state == PortState::open_normal)
    {
        return true;
    }

    if (_state == PortState::open_error)
    {
        throw std::runtime_error("Serial port " + _portName + " open error");
    }

    if (_serialPort.openPort() && _serialPort.configurePort())
    {
        _state = PortState::open_normal;
        return true;
    }
    else
    {
        _state = PortState::open_error;
        return false;
    }
}

void WirelessRF::asyncReceiverFunc(std::weak_ptr<ReceiverCallback> callback)
{
    while (_asyncActive)
    {
        char data[PACK_SIZE] = {0}; // Initialize data array
        _serialPort.receiveData(data, PACK_SIZE);

        // Lock the weak_ptr to check if callback is still valid
        if (auto cb = callback.lock())
        {
            if (data[0] == PACK_HEADER && data[6] == PACK_FOOTER)
            {
                (*cb)("success");
            }
        }
    }
}

void WirelessRF::runAsyncReceiver(std::weak_ptr<ReceiverCallback> callback)
{
    if (_state == PortState::not_initialized)
    {
        throw std::runtime_error("Please initialize serial port");
    }

    if (_state == PortState::open_error)
    {
        throw std::runtime_error("Serial port " + _portName + " open error");
    }

    if (_asyncActive)
    {
        _asyncActive.store(false);
        _receiveThread->join();
    }

    _asyncActive.store(true);
    _receiveThread.reset(new std::thread(&WirelessRF::asyncReceiverFunc, this, callback));
}