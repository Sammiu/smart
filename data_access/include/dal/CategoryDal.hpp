#pragma once

#include "BaseDal.hpp"
#include "model/CategoryModel.hpp"

using namespace std;

namespace dataAccess
{
    class CategoryDal : public BaseDal<CategoryModel>
    {
    public:
        CategoryDal() : BaseDal<CategoryModel>("category") {}

        explicit CategoryDal(shared_ptr<DataBase> &database)
            : BaseDal<CategoryModel>("category", database) {}

        virtual ~CategoryDal() {}

        int createTable();
        vector<CategoryModel> getData();
        bool getCategoryById(const int &categoryId, CategoryModel &category);
        bool insertData(const CategoryModel &data);
        bool updateData(const CategoryModel &data);
        bool deleteData(const int &id);

    private:
        void updateCategory(const CategoryModel &data);
    };
}