#ifndef CATEGORY_DAL_HPP
#define CATEGORY_DAL_HPP

#include "BaseDal.hpp"
#include "model/CategoryModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string CATEGORY_TABLE_NAME;
    class CategoryDal : public BaseDal<CategoryModel>
    {
    public:
        CategoryDal() : BaseDal<CategoryModel>(CATEGORY_TABLE_NAME) {}

        explicit CategoryDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<CategoryModel>(CATEGORY_TABLE_NAME, database) {}

        virtual ~CategoryDal() {}

        int createTable();
        std::vector<CategoryModel> getData();
        bool getCategoryById(const int &categoryId, CategoryModel &category);
        bool insertData(const CategoryModel &data);
        bool updateData(const CategoryModel &data);
        bool deleteData(const int &id);

    private:
        void updateCategory(const CategoryModel &data);
    };
}

#endif