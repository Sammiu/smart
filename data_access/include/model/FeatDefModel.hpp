#ifndef FEAT_MODEL_HPP
#define FEAT_MODEL_HPP

#include <list>

namespace dataAccess
{
    struct FeatDefModel
    {
        int id;
        int productId;
        std::string name;
        std::string identifier;
        std::string dataType;
        std::string dataTypeName;
        std::unordered_map<std::string, std::string> dataSpecs;
        std::list<std::unordered_map<std::string, std::string>> dataSpecsList;
        std::string rwFlag;
        std::string description;
        std::string createDateTime;
    };
}

#endif
