#pragma once

#ifndef CATEGORY_SERVICE_HPP
#define CATEGORY_SERVICE_HPP

#include "dal/CategoryDal.h"
#include "../dto/ResponseDto.hpp"
#include "../dto/CategoryDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace DataAccess;
using namespace std;

class CategoryService
{
private:
    CategoryDal _dal;

    CategoryModel dtoToModel(const Object<CategoryDto> &dto);

public:
    CategoryService() : _dal(CategoryDal()){};
    virtual ~CategoryService(){};

    Object<ResponseDto<Vector<Object<CategoryDto>>>> getCategorys();
    Object<ResponseDto<Object<CategoryDto>>> getCategoryById(const int &categoryId);

    Object<ResponseDto<Boolean>> createCategory(const Object<CategoryDto> &cdto);
    Object<ResponseDto<Boolean>> updateCategory(const Object<CategoryDto> &cdto);
    Object<ResponseDto<Boolean>> deleteCategory(const int &categoryId);
};

#endif