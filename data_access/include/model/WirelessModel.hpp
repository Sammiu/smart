#pragma once

using namespace std;

namespace dataAccess
{
    struct WirelessModel
    {
        int id;
        int deviceId;
        string attr;
        int attrVal;
        string cmdKey;
        string cmd;
        string createTime;
    };
}