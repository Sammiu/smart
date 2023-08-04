#include "CategoryServiceDal.h"
#include "model/CategoryServiceModel.h"

namespace DataAccess
{
    CategoryServiceModel *CategoryServiceDal::dataToObject(SQLite::Statement &query)
    {
        CategoryServiceModel *service_ptr = new CategoryServiceModel();
        service_ptr->id = query.getColumn(0);
        service_ptr->name = query.getColumn(2).getString();
        service_ptr->categoryId = query.getColumn(1);
        service_ptr->permission = query.getColumn(3);
        return service_ptr;
    }

    int CategoryServiceDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER PRIMARY KEY AUTOINCREMENT,"
                   "[categoryId] INTEGER,"
                   "[name] VARCHAR(50),"
                   "[permission] INTEGER);");
        return _database.exec(sql);
    }

    vector<shared_ptr<CategoryServiceModel>> CategoryServiceDal::getData()
    {
        vector<shared_ptr<CategoryServiceModel>> services;
        std::string sql = "select * from " + _tableName;
        SQLite::Statement query(_database, sql);
        while (query.executeStep())
        {
            shared_ptr<CategoryServiceModel> service_ptr = make_shared<CategoryServiceModel>();
            service_ptr->id = query.getColumn(1);
            service_ptr->name = query.getColumn(3).getString();
            service_ptr->categoryId = query.getColumn(2);
            service_ptr->permission = query.getColumn(4);

            services.push_back(service_ptr);
        }
        return services;
    }

    vector<CategoryServiceModel *> CategoryServiceDal::getData(int &categoryId)
    {
        vector<CategoryServiceModel *> services;
        std::string sql = "select * from " + _tableName + " where categoryId=:categoryId";
        SQLite::Statement query(_database, sql);
        query.bind(":categoryId", categoryId);
        while (query.executeStep())
        {
            CategoryServiceModel *service_ptr = dataToObject(query);
            services.push_back(service_ptr);
        }
        return services;
    }

    CategoryServiceMap CategoryServiceDal::getCategoryServiceMap(int &categoryId)
    {
        CategoryServiceMap serviceMap;
        std::string sql = "select * from " + _tableName + " where categoryId=:categoryId";
        SQLite::Statement query(_database, sql);
        query.bind(":categoryId", categoryId);
        while (query.executeStep())
        {
            CategoryServiceModel *service_ptr = dataToObject(query);
            serviceMap.insert(CategoryServiceMap::value_type(service_ptr->id, service_ptr));
        }
        return serviceMap;
    }

    int CategoryServiceDal::insertData(CategoryServiceModel &data)
    {
        std::string sql = "INSERT INTO " + _tableName + "(categoryId,name,permission)";
        sql.append(" VALUES(:categoryId,:name,:permission)");
        SQLite::Statement query(_database, sql);
        query.bind(":categoryId", data.categoryId);
        query.bind(":name", data.name);
        query.bind(":permission", data.permission);
        return query.execTheReturnRowId();
    }

    int CategoryServiceDal::updateData(CategoryServiceModel &data)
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

    int CategoryServiceDal::deleteData(int id)
    {
        std::string sql = "delete " + _tableName;
        sql.append(" where id=:id");
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}