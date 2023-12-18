#include <string>
#include "dal/CategoryAttrDal.h"
#include "model/CategoryAttrModel.h"

namespace DataAccess
{
    int CategoryAttrDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[label] VARCHAR(50) NOT NULL,"
                   "[name] VARCHAR(50) NOT NULL,"
                   "[serviceId] INTEGER CONSTRAINT [foreign_key] REFERENCES [category_services]([id]) ON DELETE CASCADE,"
                   "[value] INTEGER,"
                   "[minimum] INTEGER,"
                   "[maximum] INTEGER);");
        return _database_ptr->exec(sql);
    }

    vector<CategoryAttrModel> CategoryAttrDal::getData(const int &serviceId)
    {
        vector<CategoryAttrModel> attrs;
        std::string sql = "select * from " + _tableName + " where serviceId = :serviceId";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":serviceId", serviceId);
        while (query.executeStep())
        {
            CategoryAttrModel attr;
            attr.label = query.getColumn(1).getString();
            attr.name = query.getColumn(2).getString();
            attr.serviceId = query.getColumn(3);
            attr.value = query.getColumn(4);
            attr.minimum = query.getColumn(5);
            attr.maximum = query.getColumn(6);
            attrs.push_back(std::move(attr));
        }

        return attrs;
    }

    CategoryAttrMap CategoryAttrDal::getMapByServiceId(const int &serviceId)
    {
        CategoryAttrMap attrMap;
        std::string sql = "select * from " + _tableName + " where serviceId = :serviceId";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":serviceId", serviceId);
        while (query.executeStep())
        {
            CategoryAttrModel attr;
            attr.id = query.getColumn(0);
            attr.label = query.getColumn(1).getString();
            attr.name = query.getColumn(2).getString();
            attr.serviceId = query.getColumn(3);
            attr.value = query.getColumn(4);
            attr.minimum = query.getColumn(5);
            attr.maximum = query.getColumn(6);
            attrMap.insert({attr.id, std::move(attr)});
        }

        return attrMap;
    }

    int CategoryAttrDal::insertData(const CategoryAttrModel &data)
    {
        std::string sql = "INSERT INTO " + _tableName;
        sql.append("(label,name,serviceId,value,minimum,maximum)");
        sql.append(" VALUES(:label,:name,:serviceId,:value,:minimum,:maximum)");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":label", data.label);
        query.bind(":name", data.name);
        query.bind(":serviceId", data.serviceId);
        query.bind(":value", data.value);
        query.bind(":minimum", data.minimum);
        query.bind(":maximum", data.maximum);
        return query.exec();
    }

    int CategoryAttrDal::updateData(const CategoryAttrModel &data)
    {
        std::string sql = "UPDATE " + _tableName;
        sql.append(" set name=:name, serviceId=:serviceId, value=:value, minimum=:minimum, maximum=maximum where id=:id");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":name", data.name);
        query.bind(":serviceId", data.serviceId);
        query.bind(":value", data.value);
        query.bind(":minimum", data.minimum);
        query.bind(":maximum", data.maximum);
        query.bind(":id", data.id);
        return query.exec();
    }

    int CategoryAttrDal::deleteData(const int &id)
    {
        std::string sql = "delete from " + _tableName;
        sql.append(" where id=:id");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":id", id);
        return query.exec();
    }
}