#pragma once

#include "BaseDal.h"
#include "lib_sqlite/SQLiteCpp.h"
#include "model/CategoryAttrs.h"

class CategoryAttrsDal : public BaseDal<CategoryAttrs>
{
public:
    explicit CategoryAttrsDal(SQLite::DataBase &&database)
        : BaseDal<CategoryAttrs>("category_attrs", std::forward<SQLite::DataBase>(database)) {}

    int createTable();
    std::shared_ptr<std::vector<CategoryAttrs>> getData();
    int insertData(CategoryAttrs &data);
    int updateData(CategoryAttrs &data);
    int deleteData(int id);
};
