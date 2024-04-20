#pragma once

#include "BaseDal.hpp"
#include "model/UserModel.hpp"

using namespace SQLite;

namespace dataAccess
{
    class UserDal : public BaseDal<UserModel>
    {
    public:
        explicit UserDal(shared_ptr<DataBase> &database)
            : BaseDal<UserModel>("space", database) {}

        int createTable();
        bool exitsUser(const string &userName, const string &password);
        int updatePassword(const int &id, const string &newPwd);
        int deleteData(const int &id);
    };
}