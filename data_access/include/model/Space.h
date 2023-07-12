#pragma once

#include <string>

struct Space
{
    int id;
    std::string name;
    int parentId;
    std::string description;
    std::string createDateTime;
};
