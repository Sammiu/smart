#pragma once

#include "BaseDal.h"
#include "model/UserModel.h"
#include "lib_sqlite/SQLiteCpp.h"

using namespace SQLite;

namespace DataAccess
{
    class UserDal : public BaseDal<UserModel>
    {
    public:
        explicit UserDal(DataBase &database)
            : BaseDal<UserModel>("space", database) {}

        int createTable();
        bool exitsUser(const string &userName, const string &password);
        int updatePassword(const int &id, const string &newPwd);
        int deleteData(const int &id);
    };
}