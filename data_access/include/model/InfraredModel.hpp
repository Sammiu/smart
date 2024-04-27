#pragma once

using namespace std;

namespace dataAccess
{
    struct InfraredModel
    {
        int id;
        int deviceId;
        string ctlAttr;
        string ctlAttrDesc;
        string ctlAttrValue;
        string command;
        string createTime;
    };
}