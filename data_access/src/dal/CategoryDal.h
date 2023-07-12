#pragma once

#include "BaseDal.h"
#include "model/Category.h"
#include "lib_sqlite/SQLiteCpp.h"

class CategoryDal : public BaseDal<Category>
{
public:
    explicit CategoryDal(SQLite::DataBase &&database)
        : BaseDal<Category>("category", std::forward<SQLite::DataBase>(database)) {}

    int createTable();
    std::shared_ptr<std::vector<Category>> getData();
    int insertData(Category &data);
    int updateData(Category &data);
    int deleteData(int id);
};