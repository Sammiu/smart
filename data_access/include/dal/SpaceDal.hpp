#ifndef SPACE_DAL_HPP
#define SPACE_DAL_HPP

#include "BaseDal.hpp"
#include "model/SpaceModel.hpp"

namespace dataAccess
{
    class SpaceDal : public BaseDal<SpaceModel>
    {
    public:
        SpaceDal() : BaseDal<SpaceModel>("space") {}

        explicit SpaceDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<SpaceModel>("space", database) {}

        int createTable();
        std::vector<SpaceModel> getData();
        bool getSpaceById(const int &id, SpaceModel &space);
        bool insertData(const SpaceModel &data);
        bool updateData(const SpaceModel &data);
        bool deleteData(const int &id);
    };
}

#endif
