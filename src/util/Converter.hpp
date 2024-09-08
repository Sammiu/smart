#pragma once

#ifndef CONVERTER_HPP
#define CONVERTER_HPP

#include <vector>
#include <iomanip>
#include <sstream>

namespace util
{
    class Converter
    {

    public:
        static std::string charToHexString(const char &data);
        static std::string unsignedCharToHexString(const std::vector<unsigned char> &data);
        static std::string hexStringToBytes(const std::string &hexString);
    };
}

#endif