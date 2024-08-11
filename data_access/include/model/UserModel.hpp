#ifndef USER_MODEL_HPP
#define USER_MODEL_HPP

namespace dataAccess
{
    struct UserModel
    {
        int id;
        std::string userName;
        std::string password;
        std::string updateTime;
        std::string createTime;
    };
}

#endif