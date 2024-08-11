#ifndef SPACE_MODEL_HPP
#define SPACE_MODEL_HPP

#include <string>

namespace dataAccess
{
    struct SpaceModel
    {
    public:
        SpaceModel() : id(0), parentId(0) {}

        int id;
        int parentId;
        std::string name;
        std::string description;
        std::string createDateTime;
    };
}

#endif