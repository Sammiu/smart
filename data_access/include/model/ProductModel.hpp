#pragma once

using namespace std;

namespace dataAccess
{
    struct ProductModel
    {
        int id;
        string name;
        int categoryId;
        string categoryName;
        int nodeType;
        string description;
        string createDateTime;
    };
}
