#pragma once

#include "BaseDal.hpp"
#include "model/SpaceModel.hpp"

using namespace std;

namespace dataAccess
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
