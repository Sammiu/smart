#include <iostream>
#include "daccess/Category.h"
#include "dal/CategoryAttrDal.h"
#include "dal/CategoryDal.h"
#include "dal/CategoryServiceDal.h"
#include "model/CategoryAttrModel.h"
#include "model/CategoryModel.h"
#include "model/CategoryServiceModel.h"
#include "lib_sqlite/SQLiteCpp.h"

namespace DataAccess
{
    int Category::createTable()
    {
        try
        {
            CategoryDal dal(_database);
            CategoryServiceDal serviceDal(_database);
            CategoryAttrDal attrDal(_database);
            dal.createTable();
            serviceDal.createTable();
            attrDal.createTable();
            return SQLite::OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return SQLite::NOT_OK;
        }
    }

    vector<shared_ptr<CategoryModel>> Category::getData()
    {
        try
        {
            CategoryDal dal(_database);
            CategoryServiceDal serviceDal(_database);
            CategoryAttrDal attrDal(_database);
            vector<shared_ptr<CategoryModel>> data = dal.getData();
            for (auto category_ptr : data)
            {
                vector<CategoryServiceModel *> services = serviceDal.getData(category_ptr->id);
                for (auto service_ptr : services)
                {
                    vector<CategoryAttrModel *> attrs = attrDal.getData(service_ptr->id);
                    service_ptr->attrs = attrs;
                }
                category_ptr->services = services;
            }

            return data;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return {};
        }
    }

    int Category::insertData(CategoryModel &data)
    {
        Transaction transaction(_database);
        try
        {
            CategoryDal dal(_database);
            int categryId = dal.insertData(data);
            if (!data.services.empty())
            {
                CategoryServiceDal serviceDal(_database);
                CategoryAttrDal attrDal(_database);
                for (auto service_ptr : data.services)
                {
                    service_ptr->categoryId = categryId;
                    int serviceId = serviceDal.insertData(*service_ptr);
                    for (auto attr_ptr : service_ptr->attrs)
                    {
                        attr_ptr->serviceId = serviceId;
                        attrDal.insertData(*attr_ptr);
                    }
                }
            }

            transaction.commit();
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            transaction.rollback();
            return NOT_OK;
        }
    }

    int Category::updateData(CategoryModel &data)
    {
        Transaction transaction(_database);
        try
        {
            CategoryDal dal(_database);
            CategoryServiceDal serviceDal(_database);
            CategoryAttrDal attrDal(_database);
            dal.updateData(data);

            CategoryServiceMap serviceMap = serviceDal.getCategoryServiceMap(data.id);
            for (auto service_ptr : data.services)
            {
                if (service_ptr->id == 0) // 不存在就新增
                {
                    int serviceId = serviceDal.insertData(*service_ptr);
                    for (auto attr_ptr : service_ptr->attrs)
                    {
                        attr_ptr->serviceId = serviceId;
                        attrDal.insertData(*attr_ptr);
                    }
                }
                else // 存在就更新
                {
                    CategoryServiceModel *old_service_ptr = serviceMap.at(service_ptr->id);
                    if (old_service_ptr == nullptr || hasDataChange(*service_ptr, *old_service_ptr))
                    {
                        serviceDal.updateData(*service_ptr);
                    }
                    serviceMap.erase(service_ptr->id);
                    freeCategoryService(old_service_ptr);
                }
            }

            transaction.commit();
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            transaction.commit();
            return NOT_OK;
        }
    }

    bool Category::hasDataChange(CategoryServiceModel &newData, CategoryServiceModel &oldData)
    {
        return newData.id != oldData.id ||
               newData.name != oldData.name ||
               newData.categoryId != oldData.categoryId ||
               newData.permission != oldData.permission;
    }

    int Category::deleteData(int &&id)
    {
        Transaction transaction(_database);
        try
        {
            CategoryDal dal(_database);
            CategoryServiceDal serviceDal(_database);
            CategoryAttrDal attrDal(_database);
            dal.deleteData(forward<int>(id));
            transaction.commit();
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            transaction.rollback();
            return NOT_OK;
        }
    }
}