#include <string>
#include "SpaceDal.h"

int SpaceDal::createTable()
{
    std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
    sql.append("]("
               "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
               "[name] VARCHAR(80),"
               "[parentId] INTEGER,"
               "[description] VARCHAR(200),"
               "[createDateTime] DATETIME DEFAULT (datetime()))");

    return _database.exec(sql);
}

std::shared_ptr<std::vector<Space>> SpaceDal::getData()
{
    return nullptr;
}

int SpaceDal::insertData(Space &data)
{
    std::string sql = "INSERT INTO " + _tableName;
    sql.append(" VALUES(?,?,?)");
    SQLite::Statement query(_database, sql);
    query.bind(1, data.name);
    query.bind(2, data.parentId);
    query.bind(3, data.description);
    return query.exec();
}

int SpaceDal::updateData(Space &data)
{
    std::string sql = "UPDATE " + _tableName;
    sql.append(" set name=:name, parentId=:parentId, description=:description where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":name", data.name);
    query.bind(":parentId", data.parentId);
    query.bind(":description", data.description);
    query.bind(":id", data.id);
    return query.exec();
}

int SpaceDal::deleteData(int id)
{
    std::string sql = "delete " + _tableName;
    sql.append(" where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":id", id);
    return query.exec();
}