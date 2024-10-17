#include "dal/ProductDal.hpp"

namespace dataAccess
{
    const std::string PRODUCT_TABLE_NAME = "product";

    int ProductDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[categoryId] INTEGER,"
                       "[name] VARCHAR(50),"
                       "[nodeType] INTEGER,"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            _database_ptr->exec(sql);
            return SQLite::OK;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create product table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<ProductModel> ProductDal::getData()
    {
        std::vector<ProductModel> prods;
        try
        {
            std::string sql = "select " + _tableName + ".*,category.name,category.key from " + _tableName;
            sql.append(" left join category on " + _tableName + ".categoryId = category.id");
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                ProductModel product;
                product.id = query.getColumn(0);
                product.categoryId = query.getColumn(1);
                product.categoryName = query.getColumn(6).getString();
                product.name = query.getColumn(2).getString();
                product.nodeType = query.getColumn(3);
                product.description = query.getColumn(4).getString();
                product.createDateTime = query.getColumn(5).getString();
                prods.push_back(std::move(product));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get product", "all", "failure", e.what());
        }

        return prods;
    }

    bool ProductDal::getDataById(const int &pid, ProductModel &product)
    {
        bool hasData = false;
        try
        {
            std::string sql = "select * from " + _tableName + " where id = ?";
            SQLite::Statement query(getHandle(), sql);
            query.bind(1, pid);

            if (query.executeStep())
            {
                product.id = query.getColumn(0);
                product.categoryId = query.getColumn(1);
                product.name = query.getColumn(2).getString();
                product.nodeType = query.getColumn(3);
                product.description = query.getColumn(4).getString();
                hasData = true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get product", "id " + pid, "failure", e.what());
        }

        return hasData;
    }

    bool ProductDal::insertData(const ProductModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO " + _tableName + "(categoryId,name,nodeType,description) VALUES(:categoryId,:name,:nodeType,:description)";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":categoryId", data.categoryId);
            query.bind(":name", data.name);
            query.bind(":nodeType", data.nodeType);
            query.bind(":description", data.description);
            query.execTheReturnRowId();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert product", "name " + data.name, "failure", e.what());
            return false;
        }
    }

    bool ProductDal::updateData(const ProductModel &data)
    {
        try
        {
            std::string sql = "UPDATE " + _tableName + " set categoryId=:categoryId, name=:name, nodeType=:nodeType, description=:description where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":categoryId", data.categoryId);
            query.bind(":name", data.name);
            query.bind(":nodeType", data.nodeType);
            query.bind(":description", data.description);
            query.bind(":id", data.id);
            return query.exec() > 0;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update product", "id " + data.id, "failure", e.what());
            return false;
        }
    }

    bool ProductDal::deleteData(const int &id)
    {
        try
        {
            std::string sql = "delete from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete product", "id " + id, "failure", e.what());
            return false;
        }
    }
}