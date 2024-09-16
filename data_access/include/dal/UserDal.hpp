#ifndef USER_DAL_HPP
#define USER_DAL_HPP

#include "BaseDal.hpp"
#include "model/UserModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string USER_TABLE_NAME;
    
    class UserDal : public BaseDal<UserModel>
    {
    public:
        explicit UserDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<UserModel>(USER_TABLE_NAME, database) {}

        int createTable();
        bool exitsUser(const std::string &userName, const std::string &password);
        int updatePassword(const int &id, const std::string &newPwd);
        int deleteData(const int &id);
    };
}

#endif