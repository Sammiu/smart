#ifndef IFRARED_MODEL_HPP
#define IFRARED_MODEL_HPP

namespace dataAccess
{
    struct InfraredModel
    {
        int id;
        int deviceId;
        std::string ctlAttr;
        std::string ctlAttrDesc;
        std::string ctlAttrValue;
        std::string command;
        std::string createTime;
    };
}

#endif