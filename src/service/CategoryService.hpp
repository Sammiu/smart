#pragma once

#ifndef CATEGORY_SERVICE_HPP
#define CATEGORY_SERVICE_HPP

#include "dal/CategoryDal.hpp"
#include "ResponseDto.hpp"
#include "CategoryDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class CategoryService
{
private:
    CategoryDal _dal;

    CategoryModel dtoToModel(const oatpp::Object<CategoryDto> &dto);

public:
    CategoryService() : _dal(CategoryDal()){};
    virtual ~CategoryService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<CategoryDto>>>> getCategorys();
    oatpp::Object<ResponseDto<oatpp::Object<CategoryDto>>> getCategoryById(const int &categoryId);

    oatpp::Object<ResponseDto<Boolean>> createCategory(const oatpp::Object<CategoryDto> &cdto);
    oatpp::Object<ResponseDto<Boolean>> updateCategory(const oatpp::Object<CategoryDto> &cdto);
    oatpp::Object<ResponseDto<Boolean>> deleteCategory(const int &categoryId);
};

#endif