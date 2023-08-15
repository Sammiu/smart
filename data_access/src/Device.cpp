#include "daccess/Device.h"
#include "dal/DeviceDal.h"

using namespace SQLite;

namespace DataAccess
{

    void Device::Deleter::operator()(Devices *des_ptr)
    {
    }

    int Device::createTable()
    {
        try
        {
            DeviceDal dal(_database);
            dal.createTable();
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
            DeviceDal dal(_database);
            return dal.getDeviceById(id);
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
            DeviceDal dal(_database);
            dal.getData(*des_ptr.get());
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
            DeviceDal dal(_database);
            dal.insertData(data);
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
            DeviceDal dal(_database);
            dal.updateData(data);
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
            DeviceDal dal(_database);
            dal.deleteData(id);
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }
}