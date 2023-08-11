#include "daccess/Device.h"
#include "dal/DeviceDal.h"

using namespace SQLite;

namespace DataAccess
{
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

    vector<DeviceModel *> Device::getData()
    {
        try
        {
            DeviceDal dal(_database);
            return dal.getData();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return {};
        }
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