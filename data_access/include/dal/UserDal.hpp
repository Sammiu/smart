#ifndef USER_DAL_HPP
#define USER_DAL_HPP

#include "BaseDal.hpp"
#include "model/UserModel.hpp"

namespace dataAccess
{
    class UserDal : public BaseDal<UserModel>
    {
    public:
        explicit UserDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<UserModel>("space", database) {}

        int createTable();
        bool exitsUser(const std::string &userName, const std::string &password);
        int updatePassword(const int &id, const std::string &newPwd);
        int deleteData(const int &id);
    };
}

#endif