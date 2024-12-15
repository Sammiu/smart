#pragma once

#ifndef GLOBAL_CONSTANTS_HPP
#define GLOBAL_CONSTANTS_HPP

#include <unordered_map>
#include <string>

namespace smart
{
    namespace global
    {

        extern const int PROTOCOL_IR;
        extern const int PROTOCOL_RF;
        extern const int PROTOCOL_UNKNOWN;

        extern const std::string SMART_AIR_CONDITIONER;
        extern const std::string SMART_FAN;
        extern const std::string SMART_GATWAY;
        extern const std::string SMART_LIGHT;
        extern const std::string SMART_PANEL;
        extern const std::string SMART_SET_TOP_BOX;
        extern const std::string SMART_TELEVISION;
        extern const std::string SMART_UNKNOWN_DEVICE;

        extern const int NODE_TYPE_DEVICE;
        extern const int NODE_TYPE_GATEWAY;

        extern const std::string SMART_DEVICE_ACTION;
        extern const std::string SMART_SCENE_ACTION;

        extern const std::string SMART_DEVICE_TRIGGER;

        extern const std::string SMART_SCENE_DISABLE;
        extern const std::string SMART_SCENE_ENABLE;
        extern const std::string SMART_SCENE_EXECUTE;

        extern const std::unordered_map<int, std::string> mapOfProtocolName;
        extern const std::unordered_map<int, std::string> nodeTypeMap;
    }
}

#endif