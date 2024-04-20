#include "dal/ProductDal.hpp"

namespace dataAccess
{
    int ProductDal::createTable()
    {
        try
        {
            string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[type] INTEGER,"
                       "[name] VARCHAR(50),"
                       "[nodeType] INTEGER,"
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

    vector<ProductModel> ProductDal::getData()
    {
        vector<ProductModel> cs;
        try
        {
            string sql = "select * from " + _tableName;
            Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                ProductModel category;
                category.id = query.getColumn(0);
                category.name = query.getColumn(2).getString();
                category.nodeType = query.getColumn(3);
                category.description = query.getColumn(4).getString();
                category.createDateTime = query.getColumn(5).getString();
                cs.push_back(std::move(category));
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }

        return cs;
    }

    bool ProductDal::getDataById(const int &categoryId, ProductModel &category)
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
                category.nodeType = query.getColumn(3);
                category.description = query.getColumn(4).getString();
                hasData = true;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }

        return hasData;
    }

    bool ProductDal::insertData(const ProductModel &data)
    {
        try
        {
            string sql = "INSERT INTO " + _tableName + "(name,nodeType,description) VALUES(:name,:nodeType,:description)";
            Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":nodeType", data.nodeType);
            query.bind(":description", data.description);
            query.execTheReturnRowId();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }

        return true;
    }

    bool ProductDal::updateData(const ProductModel &data)
    {
        try
        {
            std::string sql = "UPDATE " + _tableName + " set name=:name, nodeType=:nodeType, description=:description where id=:id";
            Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":nodeType", data.nodeType);
            query.bind(":description", data.description);
            query.bind(":id", data.id);
            return query.exec() > 0;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }
    }

    bool ProductDal::deleteData(const int &id)
    {
        try
        {
            string sql = "delete from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
            return true;
        }
        catch (const exception &e)
        {
            cerr << e.what() << '\n';
            return false;
        }
    }
}