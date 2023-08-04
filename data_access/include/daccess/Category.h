#pragma once

#include <memory>
#include <vector>
#include "model/CategoryModel.h"
#include "lib_sqlite/DataBase.h"

using namespace std;
using namespace SQLite;

namespace DataAccess
{
    class Category
    {
    private:
        DataBase &_database;
        bool hasDataChange(CategoryServiceModel &newData, CategoryServiceModel &oldData);
        void freeCategoryService(CategoryServiceModel *cs_ptr)
        {
            if (cs_ptr)
            {
                delete cs_ptr;
                cs_ptr = nullptr;
            }
        }

    public:
        explicit Category(DataBase &database) : _database(database){};

        int createTable();
        vector<shared_ptr<CategoryModel>> getData();
        int insertData(CategoryModel &data);
        int updateData(CategoryModel &data);
        int deleteData(int &&id);
    };
}