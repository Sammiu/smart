#ifndef RFREQUENCY_MODEL_HPP
#define RFREQUENCY_MODEL_HPP

#include <string>

namespace dataAccess
{
    struct RFrequencyModel
    {
        int id;
        int deviceId;
        std::string attr;
        std::string name;
        std::string value;
        std::string command;
        std::string desc;
        std::string createTime;
    };
}

#endif