#pragma once

#include <string>
#include <vector>
#include <iostream>
#include "CategoryAttrModel.h"

using namespace std;

namespace DataAccess
{
    struct CategoryServiceModel
    {
        int id;
        int categoryId;
        std::string name;
        int permission;
        vector<CategoryAttrModel *> attrs;
        CategoryServiceModel()
        {
            cout << "CategoryServiceModel constructor" << endl;
        }

        CategoryServiceModel(int &&id, int &&categoryId, string name, int &&permission)
            : id(move(id)),
              categoryId(move(categoryId)),
              name(name),
              permission(move(permission))
        {
            cout << "CategoryServiceModel constructor" << endl;
        }

        ~CategoryServiceModel()
        {
            cout << "CategoryServiceModel destructor  id = " << id << endl;
            if (attrs.empty())
                return;

            for (auto attr_ptr : attrs)
            {
                delete attr_ptr;
                attr_ptr = nullptr;
            }
        }

        // CategoryServiceModel(const CategoryServiceModel &that) = delete;
        // CategoryServiceModel &operator=(const CategoryServiceModel &that) = delete;

        // CategoryServiceModel(CategoryServiceModel &&that) noexcept = default;
        // CategoryServiceModel &operator=(CategoryServiceModel &&that) = default;
    };
}
