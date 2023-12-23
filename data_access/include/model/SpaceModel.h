#pragma once

#include <string>
#include <iostream>

using namespace std;

namespace DataAccess
{
    struct SpaceModel
    {
        int id;
        int parentId;
        int level;
        string name;
        string description;
        string createDateTime;
    };
}
