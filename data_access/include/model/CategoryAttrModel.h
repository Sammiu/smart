#pragma once

#include <string>

namespace DataAccess
{
    struct CategoryAttrModel
    {
        int id;
        std::string label;
        std::string name;
        int serviceId;
        int value;
        int minimum;
        int maximum;
    };
}
