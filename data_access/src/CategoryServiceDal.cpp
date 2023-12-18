#include "dal/CategoryServiceDal.h"
#include "model/CategoryServiceModel.h"

namespace DataAccess
{
    int CategoryServiceDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER PRIMARY KEY AUTOINCREMENT,"
                   "[categoryId] INTEGER CONSTRAINT [foreign key] REFERENCES [category]([id]) ON DELETE CASCADE,"
                   "[name] VARCHAR(50),"
                   "[value] VARCHAR(50),"
                   "[description] VARCHAR(200),"
                   "[permission] INTEGER);");
        return _database_ptr->exec(sql);
    }

    vector<CategoryServiceModel> CategoryServiceDal::getData(const int &categoryId)
    {
        vector<CategoryServiceModel> services;
        std::string sql = "select * from " + _tableName + " where categoryId=:categoryId";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":categoryId", categoryId);
        while (query.executeStep())
        {
            CategoryServiceModel cs;

            cs.id = query.getColumn(0);
            cs.name = query.getColumn(2).getString();
            cs.value = query.getColumn(3).getString();
            cs.categoryId = query.getColumn(1);
            cs.description = query.getColumn(4).getString();
            cs.permission = query.getColumn(5);
            services.push_back(std::move(cs));
        }
        return services;
    }

    CategoryServiceMap CategoryServiceDal::getMapByCategoryId(const int &categoryId)
    {
        CategoryServiceMap serviceMap;
        std::string sql = "select * from " + _tableName + " where categoryId=:categoryId";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":categoryId", categoryId);
        while (query.executeStep())
        {
            CategoryServiceModel cs;

            cs.id = query.getColumn(0);
            cs.name = query.getColumn(2).getString();
            cs.value = query.getColumn(3).getString();
            cs.categoryId = query.getColumn(1);
            cs.description = query.getColumn(4).getString();
            cs.permission = query.getColumn(5);
            serviceMap.insert(CategoryServiceMap::value_type(cs.id, cs));
        }
        return serviceMap;
    }

    int CategoryServiceDal::insertData(const CategoryServiceModel &data)
    {
        std::string sql = "INSERT INTO " + _tableName + "(categoryId,name,value,description,permission)";
        sql.append(" VALUES(:categoryId,:name,:value,:description,:permission)");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":categoryId", data.categoryId);
        query.bind(":name", data.name);
        query.bind(":value", data.value);
        query.bind(":description", data.description);
        query.bind(":permission", data.permission);
        return query.execTheReturnRowId();
    }

    int CategoryServiceDal::updateData(CategoryServiceModel &data)
    {
        std::string sql = "UPDATE " + _tableName;
        sql.append(" set categoryId=:categoryId, name=:name, permission=:permission where id=:id");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":categoryId", data.categoryId);
        query.bind(":name", data.name);
        query.bind(":permission", data.permission);
        query.bind(":id", data.id);
        return query.exec();
    }

    int CategoryServiceDal::deleteData(int id)
    {
        std::string sql = "delete from" + _tableName;
        sql.append(" where id=:id");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":id", id);
        return query.exec();
    }
}