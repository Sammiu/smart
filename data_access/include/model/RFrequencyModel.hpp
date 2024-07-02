#pragma once

using namespace std;

namespace dataAccess
{
    struct RFrequencyModel
    {
        int id;
        int deviceId;
        string name;
        string value;
        string command;
        string desc;
        string createTime;
    };
}