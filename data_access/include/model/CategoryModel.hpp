#ifndef CATEGORY_MODEL_HPP
#define CATEGORY_MODEL_HPP

namespace dataAccess
{
    struct CategoryModel
    {
        int id;
        std::string key;
        std::string name;
        std::string icon;
        std::string backgorund;
        std::string description;
        std::string createDateTime;
    };
}

#endif
