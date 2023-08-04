#pragma once

#include "BaseDal.h"
#include "model/SpaceModel.h"
#include "lib_sqlite/SQLiteCpp.h"

using namespace std;

namespace DataAccess
{
    class SpaceDal : public BaseDal<SpaceModel>
    {
    public:
        explicit SpaceDal(SQLite::DataBase &database)
            : BaseDal<SpaceModel>("space", database) {}

        int createTable();
        vector<shared_ptr<SpaceModel>> getData();
         vector<SpaceModel> getData2();
        int insertData(SpaceModel &data);
        int updateData(SpaceModel &data);
        int deleteData(int &&id);
    };
}
