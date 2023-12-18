#pragma once

#include <string>

using namespace std;

namespace DataAccess
{
    struct WirelessModel
    {
        int id;
        int deviceId;
        string service;
        string attr;
        int attrVal;
        string cmdKey;
        string cmd;
        string createTime;
    };
}