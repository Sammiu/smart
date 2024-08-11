#ifndef RFREQUENCY_MODEL_HPP
#define RFREQUENCY_MODEL_HPP

namespace dataAccess
{
    struct RFrequencyModel
    {
        int id;
        int deviceId;
        std::string name;
        std::string value;
        std::string command;
        std::string desc;
        std::string createTime;
    };
}

#endif