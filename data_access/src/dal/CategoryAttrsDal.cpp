#include <string>
#include "CategoryAttrsDal.h"
#include "model/CategoryAttrs.h"

int CategoryAttrsDal::createTable()
{
    std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
    sql.append("]("
               "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
               "[name] VARCHAR(20) NOT NULL,"
               "[serviceId] INTEGER,"
               "[value] INTEGER,"
               "[minimum] INTEGER,"
               "[maximum] INTEGER);");
    return _database.exec(sql);
}

std::shared_ptr<std::vector<CategoryAttrs>> CategoryAttrsDal::getData()
{
    return nullptr;
}

int CategoryAttrsDal::insertData(CategoryAttrs &data)
{
    std::string sql = "INSERT INTO " + _tableName;
    sql.append(" VALUES(?,?,?,?,?)");
    SQLite::Statement query(_database, sql);
    query.bind(1, data.name);
    query.bind(2, data.serviceId);
    query.bind(3, data.value);
    query.bind(4, data.minimum);
    query.bind(5, data.maximum);
    return query.exec();
}

int CategoryAttrsDal::updateData(CategoryAttrs &data)
{
    std::string sql = "UPDATE " + _tableName;
    sql.append(" set name=:name, serviceId=:serviceId, value=:value, minimum=:minimum, maximum=maximum where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":name", data.name);
    query.bind(":serviceId", data.serviceId);
    query.bind(":value", data.value);
    query.bind(":minimum", data.minimum);
    query.bind(":maximum", data.maximum);
    query.bind(":id", data.id);
    return query.exec();
}

int CategoryAttrsDal::deleteData(int id)
{
    std::string sql = "delete " + _tableName;
    sql.append(" where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":id", id);
    return query.exec();
}