#include "daccess/User.h"

namespace DataAccess
{
    int User::createTable()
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

    bool User::exitsUser(const string &userName, const string &password)
    {
        try
        {
            return _dal.exitsUser(userName, password);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }
    }

    int User::updatePassword(const int &id, const string &newPwd)
    {
        try
        {
            _dal.updatePassword(id, newPwd);
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    int User::deleteData(const int &id)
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