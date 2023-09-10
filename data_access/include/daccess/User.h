#pragma once

#include <string>
#include "lib_sqlite/DataBase.h"
#include "../src/dal/UserDal.h"

using namespace std;
using namespace SQLite;

namespace DataAccess
{
    class User
    {
    private:
        UserDal _dal;

    public:
        explicit User(DataBase &databse) : _dal(UserDal(databse)){};

        int createTable();
        bool exitsUser(const string &userName, const string &password);
        int updatePassword(const int &id, const string &newPwd);
        int deleteData(const int &id);
    };
}