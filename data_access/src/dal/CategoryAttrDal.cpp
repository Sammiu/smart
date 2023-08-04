#include <string>
#include "CategoryAttrDal.h"
#include "model/CategoryAttrModel.h"

namespace DataAccess
{
    int CategoryAttrDal::createTable()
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

    vector<shared_ptr<CategoryAttrModel>> CategoryAttrDal::getData()
    {
        vector<shared_ptr<CategoryAttrModel>> attrs;
        std::string sql = "select * from " + _tableName;
        SQLite::Statement query(_database, sql);
        while (query.executeStep())
        {
            shared_ptr<CategoryAttrModel> attrs_ptr = make_shared<CategoryAttrModel>();
            attrs_ptr->id = query.getColumn(1);
            attrs_ptr->name = query.getColumn(2).getString();
            attrs_ptr->serviceId = query.getColumn(3);
            attrs_ptr->value = query.getColumn(4);
            attrs_ptr->minimum = query.getColumn(5);
            attrs_ptr->maximum = query.getColumn(6);
            attrs.push_back(attrs_ptr);
        }

        return attrs;
    }

    vector<CategoryAttrModel *> CategoryAttrDal::getData(int &serviceId)
    {
        vector<CategoryAttrModel *> attrs;
        std::string sql = "select * from " + _tableName + " where serviceId = :serviceId";
        SQLite::Statement query(_database, sql);
        query.bind(":serviceId", serviceId);
        while (query.executeStep())
        {
            CategoryAttrModel *attr_ptr = new CategoryAttrModel();
            attr_ptr->id = query.getColumn(0);
            attr_ptr->name = query.getColumn(1).getString();
            attr_ptr->serviceId = query.getColumn(2);
            attr_ptr->value = query.getColumn(3);
            attr_ptr->minimum = query.getColumn(4);
            attr_ptr->maximum = query.getColumn(5);
            attrs.push_back(attr_ptr);
        }

        return attrs;
    }

    int CategoryAttrDal::insertData(CategoryAttrModel &data)
    {
        std::string sql = "INSERT INTO " + _tableName;
        sql.append("(name,serviceId,value,minimum,maximum)");
        sql.append(" VALUES(:name,:serviceId,:value,:minimum,:maximum)");
        SQLite::Statement query(_database, sql);
        query.bind(":name", data.name);
        query.bind(":serviceId", data.serviceId);
        query.bind(":value", data.value);
        query.bind(":minimum", data.minimum);
        query.bind(":maximum", data.maximum);
        return query.exec();
    }

    int CategoryAttrDal::updateData(CategoryAttrModel &data)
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

    int CategoryAttrDal::deleteData(int id)
    {
        std::string sql = "delete " + _tableName;
        sql.append(" where id=:id");
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}