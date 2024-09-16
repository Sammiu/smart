#ifndef SPACE_DAL_HPP
#define SPACE_DAL_HPP

#include "BaseDal.hpp"
#include "model/SpaceModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string SPACE_TABLE_NAME;

    class SpaceDal : public BaseDal<SpaceModel>
    {
    public:
        SpaceDal() : BaseDal<SpaceModel>(SPACE_TABLE_NAME) {}

        explicit SpaceDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<SpaceModel>(SPACE_TABLE_NAME, database) {}

        int createTable();
        std::vector<SpaceModel> getData();
        bool getSpaceById(const int &id, SpaceModel &space);
        bool insertData(const SpaceModel &data);
        bool updateData(const SpaceModel &data);
        bool deleteData(const int &id);
    };
}

#endif
