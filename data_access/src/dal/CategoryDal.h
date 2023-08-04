#pragma once

#include "BaseDal.h"
#include "model/CategoryModel.h"
#include "lib_sqlite/SQLiteCpp.h"

using namespace std;

namespace DataAccess
{
    class CategoryDal : public BaseDal<CategoryModel>
    {
    public:
        explicit CategoryDal(SQLite::DataBase &database)
            : BaseDal<CategoryModel>("category", database) {}

        int createTable();
        vector<shared_ptr<CategoryModel>> getData();
        int insertData(CategoryModel &data);
        int updateData(CategoryModel &data);
        int deleteData(int id);
    };
}