#pragma once

#ifndef PRODUCT_SERVICE_HPP
#define PRODUCT_SERVICE_HPP

#include "dal/ProductDal.hpp"
#include "ProductDto.hpp"
#include "ResponseDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class ProductService
{
private:
    ProductDal _dal;

    ProductModel dtoToModel(const oatpp::Object<ProductDto> &dto);

public:
    ProductService() : _dal(ProductDal()){};
    virtual ~ProductService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<ProductDto>>>> getProducts();
    oatpp::Object<ResponseDto<oatpp::Object<ProductDto>>> getProductById(const int &productId);

    oatpp::Object<ResponseDto<Boolean>> createProduct(const oatpp::Object<ProductDto> &dto);
    oatpp::Object<ResponseDto<Boolean>> updateProduct(const oatpp::Object<ProductDto> &dto);
    oatpp::Object<ResponseDto<Boolean>> deleteProduct(const int &productId);
};

#endif