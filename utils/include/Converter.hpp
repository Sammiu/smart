#pragma once

#ifndef CONVERTER_HPP
#define CONVERTER_HPP

#include <vector>
#include <iomanip>
#include <sstream>

namespace smart
{
    namespace util
    {
        static std::string unsignedCharToHexString(const std::vector<unsigned char> &data)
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
    }
}

#endif