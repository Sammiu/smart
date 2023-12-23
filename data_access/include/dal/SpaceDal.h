#pragma once

#include "BaseDal.h"
#include "model/SpaceModel.h"

using namespace std;

namespace DataAccess
{
    class SpaceDal : public BaseDal<SpaceModel>
    {
    public:
        SpaceDal() : BaseDal<SpaceModel>("space") {}

        explicit SpaceDal(shared_ptr<DataBase> &database)
            : BaseDal<SpaceModel>("space", database) {}

        int createTable();
        vector<SpaceModel> getData();
        bool getSpaceById(const int &id, SpaceModel &space);
        bool insertData(const SpaceModel &data);
        bool updateData(const SpaceModel &data);
        bool deleteData(const int &id);
    };
}
