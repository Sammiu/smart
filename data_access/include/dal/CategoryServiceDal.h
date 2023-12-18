#pragma once

#include <unordered_map>
#include "BaseDal.h"
#include "model/CategoryServiceModel.h"

using namespace std;

namespace DataAccess
{
    using CategoryServiceMap = unordered_map<int, CategoryServiceModel>;

    class CategoryServiceDal : public BaseDal<CategoryServiceModel>
    {

    public:
        explicit CategoryServiceDal(shared_ptr<DataBase> &database)
            : BaseDal<CategoryServiceModel>("category_services", database) {}

        int createTable();
        vector<CategoryServiceModel> getData(const int &categoryId);
        CategoryServiceMap getMapByCategoryId(const int &categoryId);
        int insertData(const CategoryServiceModel &data);
        int updateData(CategoryServiceModel &data);
        int deleteData(int id);
    };
}
