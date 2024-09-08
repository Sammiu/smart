#pragma once

#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <unordered_map>
#include <string>

namespace smart
{
    namespace utils
    {

        extern const int PROTOCOL_IR;
        extern const int PROTOCOL_RF;
        extern const int PROTOCOL_UNKNOWN;

        extern const int DEVICE_AIR_CONDITIONER;
        extern const int DEVICE_TELEVISION;
        extern const int DEVICE_SWITCH;
        extern const int DEVICE_SET_TOP_BOX;
        extern const int DEVICE_UNKNOWN;

        extern const int NODE_TYPE_DEVICE;
        extern const int NODE_TYPE_GATEWAY;

        extern const std::string SMART_DEVICE_ACTION;
        extern const std::string SMART_SCENE_ACTION;

        extern const std::string SMART_DEVICE_TRIGGER;

        extern const std::string SMART_SCENE_DISABLE;
        extern const std::string SMART_SCENE_ENABLE;
        extern const std::string SMART_SCENE_EXECUTE;

        extern const std::unordered_map<int, std::string> mapOfProtocolName;
        extern const std::unordered_map<int, std::string> mapOfDeviceTypeName;
        extern const std::unordered_map<int, std::string> nodeTypeMap;
    }
}

#endif