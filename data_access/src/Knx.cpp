#include <iostream>
#include "daccess/Knx.h"
#include "dal/KnxDal.h"

namespace DataAccess
{
    void Knx::Deleter::operator()(Knxs *knxs_ptr)
    {
        if (knxs_ptr == nullptr)
        {
            return;
        }

        Knxs::iterator it;
        for (it = knxs_ptr->begin(); it != knxs_ptr->end(); ++it)
        {
            if (*it)
            {
                delete *it;
                *it = nullptr;
            }
        }
        delete knxs_ptr;
        knxs_ptr = nullptr;
    }

    int Knx::createTable()
    {
        try
        {
            KnxDal dal(_database);
            return dal.createTable();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
    }

    shared_ptr<Knxs> Knx::getData(int &deviceId)
    {
        shared_ptr<Knxs> knxs_ptr(new Knxs(), Deleter());
        try
        {
            KnxDal dal(_database);
            dal.getData(deviceId, *knxs_ptr.get());
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return knxs_ptr;
    }

    int Knx::insertData(KnxModel &data)
    {
        try
        {
            KnxDal dal(_database);
            return dal.insertData(data);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    int Knx::updateData(KnxModel &data)
    {
        try
        {
            KnxDal dal(_database);
            return dal.updateData(data);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    int Knx::deleteByDevice(int &deviceId)
    {
        try
        {
            KnxDal dal(_database);
            return dal.deleteByDevice(deviceId);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    int Knx::deleteById(int &id)
    {
        try
        {
            KnxDal dal(_database);
            return dal.deleteById(id);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }
}
