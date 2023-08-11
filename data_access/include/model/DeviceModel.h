#pragma once

#include <string>

using namespace std;

namespace DataAccess
{
    struct DeviceModel
    {
        int id;
        int categoryId;
        int spaceId;
        string name;
        string mac;
        int protocol;
        int serialNumber;
        string desc;
        int sort;
        string createDateTime;
    };
}