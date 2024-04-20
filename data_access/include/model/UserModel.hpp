#pragma once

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