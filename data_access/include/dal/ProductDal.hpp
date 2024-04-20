#pragma once

#include "BaseDal.hpp"
#include "model/ProductModel.hpp"

using namespace std;

namespace dataAccess
{
    const string PRODUCT_TABLE_NAME = "product";

    class ProductDal : public BaseDal<ProductModel>
    {
    public:
        ProductDal() : BaseDal<ProductModel>(PRODUCT_TABLE_NAME) {}

        explicit ProductDal(shared_ptr<DataBase> &database)
            : BaseDal<ProductModel>(PRODUCT_TABLE_NAME, database) {}

        virtual ~ProductDal() {}

        int createTable();
        vector<ProductModel> getData();
        bool getDataById(const int &categoryId, ProductModel &category);
        bool insertData(const ProductModel &data);
        bool updateData(const ProductModel &data);
        bool deleteData(const int &id);
    };
}