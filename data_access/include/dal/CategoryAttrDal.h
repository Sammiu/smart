#pragma once

#include <unordered_map>
#include "BaseDal.h"
#include "model/CategoryAttrModel.h"

using namespace std;

namespace DataAccess
{
    using CategoryAttrMap = unordered_map<int, CategoryAttrModel>;

    class CategoryAttrDal : public BaseDal<CategoryAttrModel>
    {
    private:
        CategoryAttrModel *dataToObject(SQLite::Statement &query);

    public:
        explicit CategoryAttrDal(shared_ptr<DataBase> &database)
            : BaseDal<CategoryAttrModel>("category_attrs", database) {}

        int createTable();
        vector<CategoryAttrModel> getData(const int &serviceId);
        CategoryAttrMap getMapByServiceId(const int &serviceId);
        int insertData(const CategoryAttrModel &data);
        int updateData(const CategoryAttrModel &data);
        int deleteData(const int &id);
    };
}
