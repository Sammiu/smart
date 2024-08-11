#ifndef CATEGORY_SERVICE_HPP
#define CATEGORY_SERVICE_HPP

#include "dal/CategoryDal.hpp"
#include "ResponseDto.hpp"
#include "CategoryDto.hpp"


class CategoryService
{
private:
    dataAccess::CategoryDal _dal;

   dataAccess::CategoryModel dtoToModel(const oatpp::Object<CategoryDto> &dto);

public:
    CategoryService() : _dal(dataAccess::CategoryDal()){};
    virtual ~CategoryService(){};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<CategoryDto>>>> getCategorys();
    oatpp::Object<ResponseDto<oatpp::Object<CategoryDto>>> getCategoryById(const int &categoryId);

    oatpp::Object<ResponseDto<oatpp::Boolean>> createCategory(const oatpp::Object<CategoryDto> &cdto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateCategory(const oatpp::Object<CategoryDto> &cdto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteCategory(const int &categoryId);
};

#endif