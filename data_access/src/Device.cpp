#include "daccess/Device.h"

using namespace SQLite;

namespace DataAccess
{

    void Device::Deleter::operator()(Devices *des_ptr)
    {
        if (des_ptr == nullptr)
        {
            return;
        }

        Devices::iterator it;
        for (it = des_ptr->begin(); it != des_ptr->end(); ++it)
        {
            if (*it)
            {
                delete *it;
                *it = nullptr;
            }
        }
        delete des_ptr;
        des_ptr = nullptr;
    }

    int Device::createTable()
    {
        try
        {
            _dal.createTable();
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    DeviceModel Device::getDeviceById(int &id)
    {
        try
        {
            return _dal.getDeviceById(id);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return {};
        }
    }

    shared_ptr<Devices> Device::getData()
    {
        shared_ptr<Devices> des_ptr(new Devices(), Deleter());
        try
        {
            _dal.getData(*des_ptr.get());
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return des_ptr;
    }

    int Device::insertData(DeviceModel &data)
    {
        try
        {
            _dal.insertData(data);
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    int Device::updateData(DeviceModel &data)
    {
        try
        {
            _dal.updateData(data);
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    int Device::deleteData(int &id)
    {
        try
        {
            _dal.deleteData(id);
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }
}