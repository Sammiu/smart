#pragma once

#include <memory>
#include <string>
#include <vector>
#include <iostream>
#include "CategoryAttrModel.h"

using namespace std;

namespace DataAccess
{
    struct CategoryServiceModel
    {
        int id;
        int categoryId;
        string name;
        string value;
        string description;
        int permission;
        vector<CategoryAttrModel> attrs;
    };
}
