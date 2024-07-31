#pragma once

namespace dataAccess
{
    struct SmartDeviceModel
    {
        int devId;
        std::string devName;
        int categoryId;
        std::string categoryName;
        std::string categoryKey;
        int productId;
        std::string productName;
    };
}