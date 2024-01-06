#include "dal/CategoryDal.h"
#include "dal/CategoryAttrDal.h"
#include "dal/CategoryServiceDal.h"
#include "model/CategoryModel.h"
#include "model/CategoryAttrModel.h"
#include "model/CategoryServiceModel.h"

namespace DataAccess
{
    int CategoryDal::createTable()
    {
        try
        {
            string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[type] INTEGER,"
                       "[name] varchAR(50),"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime()));");
            _database_ptr->exec(sql);
            return OK;
        }
        catch (const exception &e)
        {
            cerr << e.what() << '\n';
            return NOT_OK;
        }
    }

    vector<CategoryModel> CategoryDal::getData()
    {
        vector<CategoryModel> cs;
        try
        {
            string sql = "select * from " + _tableName;
            Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                CategoryModel category;
                category.id = query.getColumn(0);
                category.type = query.getColumn(1);
                category.name = query.getColumn(2).getString();
                category.description = query.getColumn(3).getString();
                category.createDateTime = query.getColumn(4).getString();
                cs.push_back(std::move(category));
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }

        return cs;
    }

    bool CategoryDal::getCategoryById(const int &categoryId, CategoryModel &category)
    {
        bool hasData = false;
        try
        {
            string sql = "select * from " + _tableName + " where id = ?";
            Statement query(getHandle(), sql);
            query.bind(1, categoryId);

            if (query.executeStep())
            {
                category.id = query.getColumn(0);
                category.type = query.getColumn(1);
                category.name = query.getColumn(2).getString();
                category.description = query.getColumn(3).getString();

                CategoryServiceDal sevDal(_database_ptr);

                category.services = sevDal.getData(category.id);

                if (category.services.size() > 0)
                {
                    CategoryAttrDal attrDal(_database_ptr);
                    for (auto &s : category.services)
                    {
                        s.attrs = attrDal.getData(s.id);
                    }
                }

                hasData = true;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }

        return hasData;
    }

    bool CategoryDal::insertData(const CategoryModel &data)
    {
        Transaction trsc(getDatabase());
        CategoryAttrDal attrDal(_database_ptr);
        CategoryServiceDal sevDal(_database_ptr);

        try
        {
            string sql = "INSERT INTO " + _tableName + "(name,type,description) VALUES(:name,:type,:description)";
            Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":type", data.type);
            query.bind(":description", data.description);

            int categoryId = query.execTheReturnRowId();
            for (auto cs : data.services)
            {
                cs.categoryId = categoryId;
                int serviceId = sevDal.insertData(cs);
                for (auto attr : cs.attrs)
                {
                    attr.serviceId = serviceId;
                    attrDal.insertData(attr);
                }
            }

            trsc.commit();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            trsc.rollback();
            return false;
        }

        return true;
    }

    bool CategoryDal::updateData(const CategoryModel &data)
    {
        Transaction transc(getDatabase());
        try
        {
            updateCategory(data);
            if (data.services.size() > 0)
            {
                CategoryAttrDal attrDal(_database_ptr);
                CategoryServiceDal sevDal(_database_ptr);
                CategoryServiceMap map = sevDal.getMapByCategoryId(data.id);

                for (auto service : data.services)
                {
                    if (map.count(service.id) > 0)
                    {
                        sevDal.updateData(service);
                        map.erase(service.id);
                    }
                    else
                        service.id = sevDal.insertData(service);

                    CategoryAttrMap attrMap = attrDal.getMapByServiceId(service.id);
                    for (auto attr : service.attrs)
                    {
                        if (attrMap.count(attr.id) > 0)
                        {
                            attrDal.updateData(attr);
                            attrMap.erase(service.id);
                        }
                        else
                            attrDal.insertData(attr);
                    }

                    for (const auto &attr_pair : attrMap)
                        attrDal.deleteData(attr_pair.first);
                }

                for (const auto &pair : map)
                    sevDal.deleteData(pair.first);
            }

            transc.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            transc.rollback();
            return false;
        }
    }

    void CategoryDal::updateCategory(const CategoryModel &data)
    {
        std::string sql = "UPDATE " + _tableName + " set name=:name, type=:type, description=:description where id=:id";
        SQLite::Statement query(getHandle(), sql);
        query.bind(":name", data.name);
        query.bind(":type", data.type);
        query.bind(":description", data.description);
        query.bind(":id", data.id);
        query.exec();
    }

    bool CategoryDal::deleteData(const int &id)
    {
        try
        {
            string sql = "DELETE FROM" + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            return query.exec() == OK;
        }
        catch (const exception &e)
        {
            cerr << e.what() << '\n';
            return false;
        }
    }
}