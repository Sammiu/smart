#pragma once

#include <iostream>

using namespace std;

namespace dataAccess
{
    struct CategoryModel
    {
        int id;
        string key;
        string name;
        string icon;
        string backgorund;
        string description;
        string createDateTime;
    };
}
