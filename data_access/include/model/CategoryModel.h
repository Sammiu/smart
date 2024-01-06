#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "CategoryServiceModel.h"

using namespace std;

namespace DataAccess
{
    struct CategoryModel
    {
        int id;
        string name;
        int type;
        string description;
        vector<CategoryServiceModel> services;
        string createDateTime;

        CategoryModel(){};
        ~CategoryModel(){};

        // Copy Constructor
        CategoryModel(const CategoryModel &other)
        {
            cout << "CategoryModel copy constructor  name = " << other.name << endl;
            id = other.id;
            name = other.name;
            description = other.description;
            // Deep copy for vector of shared_ptr
            services.clear();
            for (const auto &service : other.services)
            {
                services.push_back(service);
            }
            createDateTime = other.createDateTime;
        }

        // Move Constructor
        CategoryModel(CategoryModel &&other) noexcept
        {
            cout << "CategoryModel move constructor  name = " << other.name << endl;
            id = other.id;
            name = std::move(other.name);
            description = std::move(other.description);
            // Move ownership for vector of shared_ptr
            services = std::move(other.services);
            createDateTime = std::move(other.createDateTime);

            // Reset the other object to a valid state (optional)
            other.id = 0;
            other.createDateTime = "";
        }

        // Assignment Operator (Copy)
        CategoryModel &operator=(const CategoryModel &other)
        {
            cout << "CategoryModel copy assignment operator  name = " << other.name << endl;
            if (this != &other)
            {
                id = other.id;
                name = other.name;
                description = other.description;
                // Deep copy for vector of shared_ptr
                services.clear();
                for (const auto &service : other.services)
                {
                    services.push_back(service);
                }
                createDateTime = other.createDateTime;
            }
            return *this;
        }

        // Assignment Operator (Move)
        CategoryModel &operator=(CategoryModel &&other) noexcept
        {
            cout << "CategoryModel move assignment operator  name = " << other.name << endl;
            if (this != &other)
            {
                id = other.id;
                name = std::move(other.name);
                description = std::move(other.description);
                // Move ownership for vector of shared_ptr
                services = std::move(other.services);
                createDateTime = std::move(other.createDateTime);

                // Reset the other object to a valid state (optional)
                other.id = 0;
                other.createDateTime = "";
            }
            return *this;
        }
    };
}
