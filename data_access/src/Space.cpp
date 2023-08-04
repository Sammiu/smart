#include "daccess/Space.h"
#include "dal/SpaceDal.h"

namespace DataAccess
{
    int Space::createTable()
    {
        try
        {
            SpaceDal dal(_database);
            return dal.createTable();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
    }

    vector<shared_ptr<SpaceModel>> Space::getData()
    {
        try
        {
            SpaceDal dal(_database);
            return dal.getData();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return {};
        }
    }

    int Space::insertData(SpaceModel &data)
    {
        try
        {
            SpaceDal dal(_database);
            return dal.insertData(data);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
    }

    int Space::updateData(SpaceModel &data)
    {
        try
        {
            SpaceDal dal(_database);
            return dal.updateData(data);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
    }

    int Space::deleteData(int &&id)
    {
        try
        {
            SpaceDal dal(_database);
            return dal.deleteData(std::forward<int>(id));
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }

        return 0;
    }
}