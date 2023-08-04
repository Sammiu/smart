#pragma once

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
        int protocol;
        int deviceId;
        vector<CategoryServiceModel *> services;
        string createDateTime;

        ~CategoryModel()
        {
            if (services.empty())
                return;
                
            for (auto service_ptr : services)
            {
                delete service_ptr;
                service_ptr = nullptr;
            }
        }
    };
}
