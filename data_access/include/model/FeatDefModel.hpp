#pragma once

#include <list>

using namespace std;

namespace dataAccess
{
    struct FeatDefModel
    {
        int id;
        int productId;
        string name;
        string identifier;
        string dataType;
        string dataTypeName;
        std::unordered_map<string, string> dataSpecs;
        std::list<unordered_map<string, string>> dataSpecsList;
        string rwFlag;
        string description;
        string createDateTime;
    };
}
