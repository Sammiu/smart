#include "CategoryDal.h"
#include "model/Category.h"

int CategoryDal::createTable()
{
    std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
    sql.append("]("
               "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
               "[name] varchAR(50),"
               "[protocol] INTEGER NOT NULL,"
               "[deviceId] INTEGER,"
               "[createDateTime] DATETIME DEFAULT (getDateTime()));");
    return _database.exec(sql);
}

std::shared_ptr<std::vector<Category>> CategoryDal::getData()
{
    return nullptr;
}

int CategoryDal::insertData(Category &data)
{
    std::string sql = "INSERT INTO " + _tableName;
    sql.append(" VALUES(?,?,?,?)");
    SQLite::Statement query(_database, sql);
    query.bind(1, data.name);
    query.bind(2, data.protocol);
    query.bind(3, data.deviceId);
    return query.exec();
}

int CategoryDal::updateData(Category &data)
{
    std::string sql = "UPDATE " + _tableName;
    sql.append(" set name=:name, protocol=:protocol, deviceId=:deviceId where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":name", data.name);
    query.bind(":protocol", data.protocol);
    query.bind(":deviceId", data.deviceId);
    query.bind(":id", data.id);
    return query.exec();
}

int CategoryDal::deleteData(int id)
{
    std::string sql = "DELETE " + _tableName;
    sql.append(" where id=:id");
    SQLite::Statement query(_database, sql);
    query.bind(":id", id);
    return query.exec();
}