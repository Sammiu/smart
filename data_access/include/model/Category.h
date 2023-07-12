#pragma once

#include <string>
#include <memory>
#include <vector>
#include "CategoryServices.h"

struct Category
{
    int id;
    std::string name;
    int protocol;
    int deviceId;
    std::unique_ptr<std::vector<CategoryServices>> services;
    std::string createDateTime;
};
