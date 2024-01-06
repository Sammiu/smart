#pragma once

#include <string>

using namespace std;

namespace DataAccess
{
    struct DeviceModel
    {
    public:
        DeviceModel() : id(0), categoryId(0), spaceId(0), protocol(0), sort(0)
        {
        }

        uint32_t id;
        uint32_t categoryId;
        uint32_t spaceId;
        string remoteId;
        string name;
        string mac;
        string cName;
        string sName;
        uint32_t protocol;
        string serialNumber;
        uint32_t sort;
        string description;
        string createDateTime;
    };
}