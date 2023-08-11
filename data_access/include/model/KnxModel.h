#pragma once

#include <string>

using namespace std;

namespace DataAccess
{
    struct KnxModel
    {
        int id;
        int deviceId;
        int macAddress;
        string controlAddress;
        string statusAddress;
        string createTime;
    };
}