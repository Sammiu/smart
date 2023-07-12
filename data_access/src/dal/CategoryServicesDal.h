#pragma once

#include "BaseDal.h"
#include "model/CategoryServices.h"
#include "lib_sqlite/SQLiteCpp.h"

class CategoryServicesDal : public BaseDal<CategoryServices>
{
public:
    explicit CategoryServicesDal(SQLite::DataBase &&database)
        : BaseDal<CategoryServices>("category_services", std::forward<SQLite::DataBase>(database)) {}

    int createTable();
    std::shared_ptr<std::vector<CategoryServices>> getData();
    int insertData(CategoryServices &data);
    int updateData(CategoryServices &data);
    int deleteData(int id);
};
