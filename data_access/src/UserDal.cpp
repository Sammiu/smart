#include "dal/UserDal.hpp"
#include "lib_sqlite/Statement.h"

namespace dataAccess
{
    int UserDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[userName] varcHAR(50),"
                       "[userPassword] VARCHAR(50),"
                       "[updateTime] DATETIME,"
                       "[createTime] DATETIME DEFAULT(datetime()));");
            _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }

    bool UserDal::exitsUser(const std::string &userName, const std::string &userPassword)
    {
        try
        {

            std::string sql = "select count(id) from " + _tableName;
            sql.append(" where userNamme = :userName and userPassword = :userPassword");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":userName", userName);
            query.bind(":userPassword", userPassword);
            _database_ptr->execForGet(query.getQuery()).getInt();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }

    int UserDal::updatePassword(const int &id, const std::string &newPwd)
    {
        try
        {
            std::string sql = "update " + _tableName + "set password = :newPassword where id = :id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.bind(":newPassword", newPwd);
            query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }

    int UserDal::deleteData(const int &id)
    {
        try
        {
            std::string sql = "delete from " + _tableName + " where id = :id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
        return SQLite::OK;
    }
}