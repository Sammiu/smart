#ifndef PRODUCT_DAL_HPP
#define PRODUCT_DAL_HPP

#include "BaseDal.hpp"
#include "model/ProductModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string PRODUCT_TABLE_NAME;

    class ProductDal : public BaseDal<ProductModel>
    {
    public:
        ProductDal() : BaseDal<ProductModel>(PRODUCT_TABLE_NAME) {}

        explicit ProductDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<ProductModel>(PRODUCT_TABLE_NAME, database) {}

        virtual ~ProductDal() {}

        int createTable();
        std::vector<ProductModel> getData();
        bool getDataById(const int &pid, ProductModel &product);
        bool insertData(const ProductModel &data);
        bool updateData(const ProductModel &data);
        bool deleteData(const int &id);
    };
}

#endif