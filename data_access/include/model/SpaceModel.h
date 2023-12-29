#pragma once

#include <string>
#include <iostream>

using namespace std;

namespace DataAccess
{
    struct SpaceModel
    {
    public:
        SpaceModel() : id(0), parentId(0) {}

        int id;
        int parentId;
        string name;
        string description;
        string createDateTime;
    };
}
