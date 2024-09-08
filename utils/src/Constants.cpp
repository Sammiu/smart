#include "Constants.hpp"

namespace smart
{
    namespace utils
    {
        const int PROTOCOL_UNKNOWN = 0;
        const int PROTOCOL_IR = 1;
        const int PROTOCOL_RF = 2;

        const std::unordered_map<int, std::string> mapOfProtocolName = {
            {PROTOCOL_UNKNOWN, "未知协议"},
            {PROTOCOL_IR, "红外"},
            {PROTOCOL_RF, "射频"}};

        const int DEVICE_UNKNOWN = 0;
        const int DEVICE_SWITCH = 1;
        const int DEVICE_AIR_CONDITIONER = 2;
        const int DEVICE_TELEVISION = 3;
        const int DEVICE_SET_TOP_BOX = 4;

        const std::unordered_map<int, std::string> mapOfDeviceTypeName = {
            {DEVICE_UNKNOWN, "未知设备"},
            {DEVICE_SWITCH, "开关"},
            {DEVICE_AIR_CONDITIONER, "空调"},
            {DEVICE_TELEVISION, "电视机"},
            {DEVICE_SET_TOP_BOX, "机顶盒"}};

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