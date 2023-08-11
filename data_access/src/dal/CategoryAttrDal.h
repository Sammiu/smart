#pragma once

#include <unordered_map>
#include "BaseDal.h"
#include "lib_sqlite/SQLiteCpp.h"
#include "model/CategoryAttrModel.h"

using namespace std;

namespace DataAccess
{
    using CategoryAttrMap = unordered_map<int, CategoryAttrModel *>;
    class CategoryAttrDal : public BaseDal<CategoryAttrModel>
    {
    private:
        CategoryAttrModel *dataToObject(SQLite::Statement &query);

    public:
        explicit CategoryAttrDal(SQLite::DataBase &database)
            : BaseDal<CategoryAttrModel>("category_attrs", database) {}

        int createTable();
        vector<CategoryAttrModel *> getData(int &serviceId);
        CategoryAttrMap getCategoryAttrMap(int &serviceId);
        int insertData(CategoryAttrModel &data);
        int updateData(CategoryAttrModel &data);
        int deleteData(int id);
    };
}
