#pragma once

#include <unordered_map>
#include "BaseDal.h"
#include "model/CategoryServiceModel.h"
#include "lib_sqlite/SQLiteCpp.h"

using namespace std;

namespace DataAccess
{
    using CategoryServiceMap = unordered_map<int, CategoryServiceModel *>;

    class CategoryServiceDal : public BaseDal<CategoryServiceModel>
    {
    private:
        CategoryServiceModel *dataToObject(SQLite::Statement &query);

    public:
        explicit CategoryServiceDal(SQLite::DataBase &database)
            : BaseDal<CategoryServiceModel>("category_services", database) {}

        int createTable();
        vector<shared_ptr<CategoryServiceModel>> getData();
        vector<CategoryServiceModel *> getData(int &categoryId);
        CategoryServiceMap getCategoryServiceMap(int &categoryId);
        int insertData(CategoryServiceModel &data);
        int updateData(CategoryServiceModel &data);
        int deleteData(int id);
    };
}
