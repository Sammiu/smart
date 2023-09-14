#pragma once

#include <memory>
#include <vector>
#include "model/CategoryModel.h"
#include "lib_sqlite/DataBase.h"
#include "../src/dal/CategoryDal.h"

using namespace std;
using namespace SQLite;

namespace DataAccess
{
    using Categorys = vector<CategoryModel *>;

    class Category
    {
    private:
        CategoryDal _dal;
        DataBase &_database;

    public:
        explicit Category(DataBase &database)
            : _dal(CategoryDal(database)),
              _database(database){};


        struct Deleter
        {
            void operator()(Categorys *cs_ptr);
        };

        int createTable();
        shared_ptr<Categorys> getData();
        int insertData(CategoryModel &data);
        int updateData(CategoryModel &data);
        int deleteData(int &&id);

    private:
        bool hasAttrDataChanged(CategoryAttrModel &newData, CategoryAttrModel &oldData);
        bool hasServiceDataChanged(CategoryServiceModel &newData, CategoryServiceModel &oldData);
        void freeAttr(CategoryAttrModel *attr_ptr)
        {
            if (attr_ptr)
            {
                delete attr_ptr;
                attr_ptr = nullptr;
            }
        }
        void freeService(CategoryServiceModel *cs_ptr)
        {
            if (cs_ptr)
            {
                delete cs_ptr;
                cs_ptr = nullptr;
            }
        }
    };
}