#pragma once

#include "BaseDal.h"
#include "model/Space.h"
#include "lib_sqlite/SQLiteCpp.h"

class SpaceDal : public BaseDal<Space>
{
public:
    explicit SpaceDal(SQLite::DataBase &&database)
        : BaseDal<Space>("space", std::forward<SQLite::DataBase>(database)) {}

    int createTable();
    std::shared_ptr<std::vector<Space>> getData();
    int insertData(Space &data);
    int updateData(Space &data);
    int deleteData(int id);
};
