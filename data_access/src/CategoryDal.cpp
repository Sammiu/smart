#include "dal/CategoryDal.hpp"

namespace dataAccess
{
    const std::string CATEGORY_TABLE_NAME = "category";

    int CategoryDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[key] varchAR(50),"
                       "[name] varchAR(50),"
                       "[icon] varchAR(100),"
                       "[backgorund] varchAR(100),"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            _database_ptr->exec(sql);
            return SQLite::OK;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create category table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<CategoryModel> CategoryDal::getData()
    {
        std::vector<CategoryModel> cs;
        try
        {
            std::string sql = "select * from " + _tableName;
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                CategoryModel category;
                category.id = query.getColumn(0);
                category.key = query.getColumn(1).getString();
                category.name = query.getColumn(2).getString();
                category.description = query.getColumn(5).getString();
                category.createDateTime = query.getColumn(6).getString();
                cs.push_back(std::move(category));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get category", "all", "failure", e.what());
        }

        return cs;
    }

    bool CategoryDal::getCategoryById(const int &categoryId, CategoryModel &category)
    {
        bool hasData = false;
        try
        {
            std::string sql = "select * from " + _tableName + " where id = :id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", categoryId);

            if (query.executeStep())
            {
                category.id = query.getColumn(0);
                category.key = query.getColumn(1).getString();
                category.name = query.getColumn(2).getString();
                category.description = query.getColumn(5).getString();
                category.createDateTime = query.getColumn(6).getString();
                hasData = true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get category", "categoryId " + categoryId, "failure", e.what());
        }

        return hasData;
    }

    bool CategoryDal::insertData(const CategoryModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO " + _tableName + "(key,name,description) VALUES(:key,:name,:description)";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":key", data.key);
            query.bind(":name", data.name);
            query.bind(":description", data.description);
            return query.execTheReturnRowId() > 0;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert category", "name " + data.name, "failure", e.what());
            return false;
        }
    }

    bool CategoryDal::updateData(const CategoryModel &data)
    {
        try
        {
            std::string sql = "UPDATE " + _tableName + " set key=:key,name=:name,description=:description where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":key", data.key);
            query.bind(":name", data.name);
            query.bind(":description", data.description);
            query.bind(":id", data.id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update category", "categoryId " + data.id, "failure", e.what());
            return false;
        }
    }

    bool CategoryDal::deleteData(const int &id)
    {
        try
        {
            std::string sql = "DELETE FROM " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete category", "categoryId " + id, "failure", e.what());
            return false;
        }
    }
}