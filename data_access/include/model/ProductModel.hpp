#ifndef PRODUCT_MODEL_HPP
#define PRODUCE_MODEL_HPP

namespace dataAccess
{
    struct ProductModel
    {
        int id;
        std::string name;
        int categoryId;
        std::string categoryName;
        int nodeType;
        std::string description;
        std::string createDateTime;
    };
}

#endif