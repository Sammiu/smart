#include <iostream>
#include "daccess/Knx.h"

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
            return _dal.createTable();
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
            _dal.getData(deviceId, *knxs_ptr.get());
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
            return _dal.insertData(data);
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
            return _dal.updateData(data);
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
            return _dal.deleteByDevice(deviceId);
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
            return _dal.deleteById(id);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }
}
