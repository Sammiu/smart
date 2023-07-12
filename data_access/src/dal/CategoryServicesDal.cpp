#include "CategoryServicesDal.h"
#include "model/CategoryServices.h"

int CategoryServicesDal::createTable()
{
    std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
    sql.append("]("
               "[id] INTEGER PRIMARY KEY AUTOINCREMENT,"
               "[categoryId] INTEGER,"
               "[name] VARCHAR(50),"
               "[permission] INTEGER);");
    return _database.exec(sql);
}

std::shared_ptr<std::vector<CategoryServices>> CategoryServicesDal::getData()
{
    return nullptr;
}

int CategoryServicesDal::insertData(CategoryServices &data)
{
    std::string sql = "INSERT INTO " + _tableName;
    sql.append(" VALUES(?,?,?)");
    SQLite::Statement query(_database, sql);
    query.bind(1, data.categoryId);
    query.bind(2, data.name);
    query.bind(3, data.permission);
    return query.exec();
}

int CategoryServicesDal::updateData(CategoryServices &data)
{
    std::string sql = "UPDATE " + _tableName;
    sql.append(" set categoryId=:categoryId, name=:name, permission=:permission where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":categoryId", data.categoryId);
    query.bind(":name", data.name);
    query.bind(":permission", data.permission);
    query.bind(":id", data.id);
    return query.exec();
}

int CategoryServicesDal::deleteData(int id)
{
    std::string sql = "delete " + _tableName;
    sql.append(" where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":id", id);
    return query.exec();
}