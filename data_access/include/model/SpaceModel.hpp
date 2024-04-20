#pragma once

#include <string>

using namespace std;

namespace dataAccess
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
