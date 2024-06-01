#include "Converter.hpp"

namespace util
{
    std::string Converter::unsignedCharToHexString(const std::vector<unsigned char> &data)
    {
        std::stringstream ss;
        ss << std::hex << std::setfill('0');
        for (unsigned char byte : data)
        {
            ss << std::setw(2) << static_cast<int>(byte) << ' ';
        }
        std::string value = ss.str();
        value.pop_back();
        return value;
    }

    std::string Converter::hexStringToBytes(const std::string &hexString)
    {
        std::istringstream iss(hexString);
        std::string token;
        std::vector<unsigned char> bytes;

        while (iss >> std::setw(2) >> token)
        {
            unsigned char byte = std::stoi(token, nullptr, 16);
            bytes.push_back(byte);
        }

        return std::string(bytes.begin(), bytes.end());
    }
}