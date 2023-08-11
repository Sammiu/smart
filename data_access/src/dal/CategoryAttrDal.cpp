#include <string>
#include "CategoryAttrDal.h"
#include "model/CategoryAttrModel.h"

namespace DataAccess
{
    CategoryAttrModel *CategoryAttrDal::dataToObject(SQLite::Statement &query)
    {
        CategoryAttrModel *attr_ptr = new CategoryAttrModel();
        attr_ptr->id = query.getColumn(1);
        attr_ptr->name = query.getColumn(2).getString();
        attr_ptr->serviceId = query.getColumn(3);
        attr_ptr->value = query.getColumn(4);
        attr_ptr->minimum = query.getColumn(5);
        attr_ptr->maximum = query.getColumn(6);
        return attr_ptr;
    }

    int CategoryAttrDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[name] VARCHAR(20) NOT NULL,"
                   "[serviceId] INTEGER CONSTRAINT [foreign_key] REFERENCES [category_services]([id]) ON DELETE CASCADE,"
                   "[value] INTEGER,"
                   "[minimum] INTEGER,"
                   "[maximum] INTEGER);");
        return _database.exec(sql);
    }

    vector<CategoryAttrModel *> CategoryAttrDal::getData(int &serviceId)
    {
        vector<CategoryAttrModel *> attrs;
        std::string sql = "select * from " + _tableName + " where serviceId = :serviceId";
        SQLite::Statement query(_database, sql);
        query.bind(":serviceId", serviceId);
        while (query.executeStep())
        {
            CategoryAttrModel *attr_ptr = dataToObject(query);
            attrs.push_back(attr_ptr);
        }

        return attrs;
    }

    CategoryAttrMap CategoryAttrDal::getCategoryAttrMap(int &serviceId)
    {
        CategoryAttrMap attrMap;
        std::string sql = "select * from " + _tableName + " where serviceId = :serviceId";
        SQLite::Statement query(_database, sql);
        query.bind(":serviceId", serviceId);
        while (query.executeStep())
        {
            CategoryAttrModel *attr_ptr = dataToObject(query);
            attrMap.insert({attr_ptr->id, attr_ptr});
        }

        return attrMap;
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
        std::string sql = "delete from " + _tableName;
        sql.append(" where id=:id");
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}