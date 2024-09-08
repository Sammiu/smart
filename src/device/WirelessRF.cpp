#include "WirelessRF.hpp"

const unsigned short int PACK_SIZE = 7;
const char PACK_FOOTER = 0xdf;
const char PACK_HEADER = 0xfd;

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
        auto cb = callback.lock();

        if (cb && data[0] == PACK_HEADER && data[6] == PACK_FOOTER)
        {
            std::string value;
            value.append(util::Converter::charToHexString(data[2]));
            value.append(util::Converter::charToHexString(data[3]));
            value.append(util::Converter::charToHexString(data[4]));
            (*cb)(value);
        }
    }
}

void WirelessRF::terminate()
{
    if (_asyncActive.load())
    {
        _asyncActive.store(false);
        if (_receiveThread->joinable())
        {
            _receiveThread->join();
        }
    }
}

void WirelessRF::runAsyncReceiver(std::weak_ptr<ReceiverCallback> callback)
{
    if (_state.load() == PortState::not_initialized)
    {
        throw std::runtime_error("Please initialize serial port");
    }

    if (_state.load() == PortState::open_error)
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