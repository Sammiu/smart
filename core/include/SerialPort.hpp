#pragma once

#ifndef SERIAL_PORT_hpp
#define SERIAL_PORT_hpp

#include <iostream>
#include <string>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include "util/OperationLogger.hpp"

namespace core
{
    class SerialPort
    {
    private:
        int _baudRate;
        int _fileDesc;
        std::string _portName;

    public:
        SerialPort(const std::string &portName, int baudRate)
            : _baudRate(baudRate), _fileDesc(-1), _portName(portName) {}

        ~SerialPort();

        bool openPort();
        void closePort();
        bool configurePort();
        int sendData(const std::string &data);
        bool receiveData(char *data, int dataSize);
    };
}

#endif