#include "SerialPort.hpp"

namespace core
{
    SerialPort::~SerialPort()
    {
        if (_fileDesc != -1)
        {
            closePort();
        }
    }

    bool SerialPort::openPort()
    {
        _fileDesc = open(_portName.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
        if (_fileDesc == -1)
        {
            std::cerr << "Unable to open " << _portName << ": " << strerror(errno) << std::endl;
            common::OperationLogger::logFuntionError("open", "SerialPort", "failure", "Unable to open " + _portName + ": " + strerror(errno));
            return false;
        }
        else
        {
            fcntl(_fileDesc, F_SETFL, 0);
            return true;
        }
    }

    void SerialPort::closePort()
    {
        close(_fileDesc);
        _fileDesc = -1;
    }

    bool SerialPort::configurePort()
    {
        if (_fileDesc == -1)
        {
            std::cerr << "Unable to open " << _portName << ": " << strerror(errno) << std::endl;
            common::OperationLogger::logFuntionError("configurePort", "SerialPort", "failure", "Unable to open " + _portName + ": " + strerror(errno));
            return false;
        }

        struct termios options;
        tcgetattr(_fileDesc, &options); // 获取当前串口设置

        cfsetispeed(&options, _baudRate); // 设置输入波特率
        cfsetospeed(&options, _baudRate); // 设置输出波特率

        options.c_cflag |= (CLOCAL | CREAD); // 设置本地模式和读取允许
        options.c_cflag &= ~CSIZE;           // 清除字符大小设置的掩码
        options.c_cflag |= CS8;              // 设置字符大小为8位
        options.c_cflag &= ~PARENB;          // 禁用奇偶校验
        options.c_cflag &= ~CSTOPB;          // 设置为1个停止位
        options.c_cflag &= ~CRTSCTS;         // 禁用硬件流控制

        options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // 禁用规范输入、回显、回显擦除字符和信号处理

        options.c_iflag &= ~(IXON | IXOFF | IXANY); // 禁用软件流控制

        options.c_oflag &= ~OPOST; // 禁用输出处理

        tcsetattr(_fileDesc, TCSANOW, &options); // 将设置应用到串口
        return true;
    }

    int SerialPort::sendData(const std::string &data)
    {
        if (_fileDesc == -1)
        {
            std::cerr << "Port not open" << std::endl;
            common::OperationLogger::logFuntionError("sendData", "SerialPort", "failure", _portName + " Port not open");
            return -1;
        }
        int n = write(_fileDesc, data.c_str(), data.size());
        if (n < 0)
        {
            std::cerr << "Write failed: " << strerror(errno) << std::endl;
            common::OperationLogger::logFuntionError("sendData", "SerialPort", "failure", "Write failed: " + _portName + ": " + strerror(errno));
        }
        return n;
    }

    bool SerialPort::receiveData(char *data, int dataSize)
    {
        if (_fileDesc == -1)
        {
            std::cerr << "Port not open" << std::endl;
            common::OperationLogger::logFuntionError("receiveData", "SerialPort", "failure", _portName + " Port not open");
            return -1;
        }
        char buffer[dataSize];
        int n = read(_fileDesc, buffer, dataSize);
        if (n < 0)
        {
            if (errno == EIO)
            {
                std::cerr << "Device disconnected" << std::endl;
                common::OperationLogger::logFuntionError("receiveData", "SerialPort", "failure", _portName + " port disconnected");
                closePort();
            }
            std::cerr << "Read failed: " << strerror(errno) << std::endl;
            common::OperationLogger::logFuntionError("receiveData", "SerialPort", "failure", "Read failed: " + _portName + ": " + strerror(errno));
        }
        else
        {
            std::memcpy(data, buffer, dataSize);
        }
        return n;
    }
}