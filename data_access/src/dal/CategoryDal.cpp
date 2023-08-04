#include "CategoryDal.h"
#include "model/CategoryModel.h"

namespace DataAccess
{
    int CategoryDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[name] varchAR(50),"
                   "[protocol] INTEGER NOT NULL,"
                   "[deviceId] INTEGER,"
                   "[createDateTime] DATETIME DEFAULT (datetime()));");
        return _database.exec(sql);
    }

    vector<shared_ptr<CategoryModel>> CategoryDal::getData()
    {
        vector<shared_ptr<CategoryModel>> categorys;
        std::string sql = "select * from " + _tableName;
        SQLite::Statement query(_database, sql);
        while (query.executeStep())
        {
            shared_ptr<CategoryModel> category_ptr = make_shared<CategoryModel>();
            category_ptr->id = query.getColumn(0);
            category_ptr->name = query.getColumn(1).getString();
            category_ptr->protocol = query.getColumn(2);
            category_ptr->deviceId = query.getColumn(3);
            category_ptr->createDateTime = query.getColumn(4).getString();
            categorys.push_back(category_ptr);
        }

        return categorys;
    }

    int CategoryDal::insertData(CategoryModel &data)
    {
        std::string sql = "INSERT INTO " + _tableName + "(name,protocol)";
        sql.append(" VALUES(:name,:protocol)");
        SQLite::Statement query(_database, sql);
        query.bind(":name", data.name);
        query.bind(":protocol", data.protocol);
        return query.exec();
    }

    int CategoryDal::updateData(CategoryModel &data)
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
}