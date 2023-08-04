#pragma once

#include "BaseDal.h"
#include "lib_sqlite/SQLiteCpp.h"
#include "model/CategoryAttrModel.h"

using namespace std;

namespace DataAccess
{
    class CategoryAttrDal : public BaseDal<CategoryAttrModel>
    {
    public:
        explicit CategoryAttrDal(SQLite::DataBase &database)
            : BaseDal<CategoryAttrModel>("category_attrs", database) {}

        int createTable();
        vector<shared_ptr<CategoryAttrModel>> getData();
        vector<CategoryAttrModel *> getData(int &serviceId);
        int insertData(CategoryAttrModel &data);
        int updateData(CategoryAttrModel &data);
        int deleteData(int id);
    };
}
