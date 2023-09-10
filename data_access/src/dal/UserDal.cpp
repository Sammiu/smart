#pragma once

#include "UserDal.h"
#include "lib_sqlite/Statement.h"

namespace DataAccess
{
    int UserDal::createTable()
    {
        string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[userName] varcHAR(50),"
                   "[userPassword] VARCHAR(50),"
                   "[updateTime] DATETIME,"
                   "[createTime] DATETIME DEFAULT(datetime()));");
        return _database.exec(sql);
    }

    bool UserDal::exitsUser(const string &userName, const string &userPassword)
    {
        string sql = "select count(id) from " + _tableName;
        sql.append(" where userNamme = :userName and userPassword = :userPassword");
        Statement query(_database, sql);
        query.bind(":userName", userName);
        query.bind(":userPassword", userPassword);
        return _database.execForGet(query.getQuery()).getInt() > 0;
    }

    int UserDal::updatePassword(const int &id, const string &newPwd)
    {
        string sql = "update " + _tableName + "set password = :newPassword where id = :id";
        Statement query(_database, sql);
        query.bind(":id", id);
        query.bind(":newPassword", newPwd);
        return query.exec();
    }

    int UserDal::deleteData(const int &id)
    {
        
        std::string sql = "delete from " + _tableName + " where id = :id";
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}