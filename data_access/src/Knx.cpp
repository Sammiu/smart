#include <iostream>
#include "daccess/Knx.h"
#include "dal/KnxDal.h"

namespace DataAccess
{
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

    vector<KnxModel *> Knx::getData(int &deviceId)
    {
        try
        {
            KnxDal dal(_database);
            return dal.getData(deviceId);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return {};
        }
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
