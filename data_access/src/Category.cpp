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
    bool Category::hasAttrDataChanged(CategoryAttrModel &newData, CategoryAttrModel &oldData)
    {
        return newData.id != oldData.id ||
               newData.name != oldData.name ||
               newData.maximum != oldData.maximum ||
               newData.minimum != oldData.minimum ||
               newData.value != oldData.value;
    }

    bool Category::hasServiceDataChanged(CategoryServiceModel &newData, CategoryServiceModel &oldData)
    {
        return newData.id != oldData.id ||
               newData.name != oldData.name ||
               newData.categoryId != oldData.categoryId ||
               newData.permission != oldData.permission;
    }

    void Category::Deleter::operator()(Categorys *cs_ptr)
    {
        if (cs_ptr == nullptr)
        {
            return;
        }

        Categorys::iterator it;
        for (it = cs_ptr->begin(); it != cs_ptr->end(); ++it)
        {
            if (*it)
            {
                delete *it;
                *it = nullptr;
            }
        }
        delete cs_ptr;
        cs_ptr = nullptr;
    }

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

    shared_ptr<Categorys> Category::getData()
    {
        shared_ptr<Categorys> cs_ptr(new Categorys(), Deleter());
        try
        {
            CategoryDal dal(_database);
            CategoryServiceDal serviceDal(_database);
            CategoryAttrDal attrDal(_database);
            auto &data = *cs_ptr.get();
            dal.getData(data);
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
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return cs_ptr;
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
                CategoryServiceModel &service = *service_ptr;
                if (service.id == 0) // service 不存在就新增
                {
                    int serviceId = serviceDal.insertData(service);
                    for (auto attr_ptr : service.attrs)
                    {
                        attr_ptr->serviceId = serviceId;
                        attrDal.insertData(*attr_ptr);
                    }
                }
                else // service 存在就更新
                {
                    CategoryServiceModel *old_service_ptr = serviceMap[service.id];
                    if (old_service_ptr == nullptr || hasServiceDataChanged(service, *old_service_ptr))
                        serviceDal.updateData(*service_ptr);

                    CategoryAttrMap attrMap = attrDal.getCategoryAttrMap(service.id);
                    for (auto attr_ptr : service_ptr->attrs)
                    {
                        CategoryAttrModel &attr = *attr_ptr;
                        if (attr.id == 0) // attr 不存在就新增
                        {
                            attr.serviceId = service.id;
                            attrDal.insertData(attr);
                        }
                        else // attr 存在就更新
                        {
                            CategoryAttrModel *old_attr_ptr = attrMap[attr.id];
                            if (old_attr_ptr == nullptr || hasAttrDataChanged(attr, *old_attr_ptr))
                                attrDal.updateData(attr);
                            attrMap.erase(attr.id);
                            freeAttr(old_attr_ptr);
                        }
                    }

                    for (pair<int, CategoryAttrModel *> amap : attrMap)
                    {
                        freeAttr(amap.second);
                    }

                    serviceMap.erase(service.id);
                    freeService(old_service_ptr);
                }
            }

            for (pair<int, CategoryServiceModel *> smap : serviceMap)
            {
                serviceDal.deleteData(smap.second->id);
                freeService(smap.second);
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