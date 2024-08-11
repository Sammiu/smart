#ifndef WORELESS_MODEL_HPP
#define WORELESS_MODEL_HPP

namespace dataAccess
{
    struct WirelessModel
    {
        int id;
        int deviceId;
        std::string attr;
        int attrVal;
        std::string cmdKey;
        std::string cmd;
        std::string createTime;
    };
}

#endif