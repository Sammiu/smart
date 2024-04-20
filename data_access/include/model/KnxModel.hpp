#pragma once

using namespace std;

namespace dataAccess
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