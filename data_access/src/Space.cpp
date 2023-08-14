#include "daccess/Space.h"
#include "dal/SpaceDal.h"

namespace DataAccess
{

    void Space::Deleter::operator()(Spaces *sces_ptr)
    {
        if (sces_ptr == nullptr)
        {
            return;
        }

        Spaces::iterator it;
        for (it = sces_ptr->begin(); it != sces_ptr->end(); ++it)
        {
            if (*it)
            {
                delete *it;
                *it = nullptr;
            }
        }
        delete sces_ptr;
        sces_ptr = nullptr;
    }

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

    shared_ptr<Spaces> Space::getData()
    {
        shared_ptr<Spaces> sces_ptr = make_shared<Spaces>(new Spaces(), Space::Deleter());
        try
        {
            SpaceDal dal(_database);
            dal.getData(sces_ptr.get());
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return sces_ptr;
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