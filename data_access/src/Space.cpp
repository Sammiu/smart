#include "daccess/Space.h"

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
            return _dal.createTable();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
    }

    shared_ptr<Spaces> Space::getData()
    {
        shared_ptr<Spaces> sces_ptr(new Spaces(), Deleter());
        try
        {
            _dal.getData(*sces_ptr.get());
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
            return _dal.insertData(data);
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
            return _dal.updateData(data);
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
            return _dal.deleteData(std::forward<int>(id));
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }

        return 0;
    }
}