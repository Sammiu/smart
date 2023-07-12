#pragma once

#include <string>
#include <memory>
#include <vector>
#include "CategoryAttrs.h"

struct CategoryServices
{
    int id;
    int categoryId;
    std::string name;
    int permission;
    std::unique_ptr<std::vector<CategoryAttrs>> attrs;
};
