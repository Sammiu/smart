#pragma once

using namespace std;

namespace dataAccess
{
    struct DeviceModel
    {
    public:
        DeviceModel() : id(0), productId(0), spaceId(0), protocol(0)
        {
        }

        uint32_t id;
        uint32_t productId;
        uint32_t spaceId;
        string remoteId;
        string categoryKey;
        string name;
        string mac;
        string enName;
        string productName;
        string spaceName;
        uint32_t protocol;
        string serialNumber;
        string description;
        string createDateTime;
    };
}