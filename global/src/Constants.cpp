#include "Constants.hpp"

namespace smart
{
    namespace global
    {
        const int PROTOCOL_UNKNOWN = 0;
        const int PROTOCOL_IR = 1;
        const int PROTOCOL_RF = 2;

        const std::unordered_map<int, std::string> mapOfProtocolName = {
            {PROTOCOL_UNKNOWN, "未知协议"},
            {PROTOCOL_IR, "红外"},
            {PROTOCOL_RF, "射频"}};

         const std::string SMART_AIR_CONDITIONER = "air_conditioner";
         const std::string SMART_FAN = "fan";
         const std::string SMART_GATWAY = "gateway";
         const std::string SMART_LIGHT = "light";
         const std::string SMART_PANEL = "panel";
         const std::string SMART_SET_TOP_BOX = "set_top_box";
         const std::string SMART_TELEVISION = "television";
         const std::string SMART_UNKNOWN_DEVICE = "unknown";


        const int NODE_TYPE_DEVICE = 1;
        const int NODE_TYPE_GATEWAY = 2;

        const std::unordered_map<int, std::string> nodeTypeMap = {
            {NODE_TYPE_DEVICE, "设备"},
            {NODE_TYPE_GATEWAY, "网关"}};

        const std::string SMART_DEVICE_ACTION = "smart_device_action";
        const std::string SMART_SCENE_ACTION = "smart_scene_action";

        const std::string SMART_DEVICE_TRIGGER = "smart_device_trigger";

        const std::string SMART_SCENE_DISABLE = "smart_scene_disable";
        const std::string SMART_SCENE_ENABLE = "smart_scene_enable";
        const std::string SMART_SCENE_EXECUTE = "smart_scene_execute";
    }
}