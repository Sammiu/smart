#pragma once

#include "BaseDal.h"
#include "model/SpaceModel.h"

using namespace std;

namespace DataAccess
{
    class SpaceDal : public BaseDal<SpaceModel>
    {
    public:
        explicit SpaceDal(shared_ptr<DataBase> &database)
            : BaseDal<SpaceModel>("space", database) {}

        int createTable();
        void getData(vector<SpaceModel *> &sces_ptr);
        int insertData(SpaceModel &data);
        int updateData(SpaceModel &data);
        int deleteData(int &&id);
    };
}
