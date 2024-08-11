#ifndef PRODUCT_SERVICE_HPP
#define PRODUCT_SERVICE_HPP

#include "dal/ProductDal.hpp"
#include "ProductDto.hpp"
#include "ResponseDto.hpp"

class ProductService
{
private:
    dataAccess::ProductDal _dal;

    dataAccess::ProductModel dtoToModel(const oatpp::Object<ProductDto> &dto);

public:
    ProductService() : _dal(dataAccess::ProductDal()){};
    virtual ~ProductService(){};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<ProductDto>>>> getProducts();
    oatpp::Object<ResponseDto<oatpp::Object<ProductDto>>> getProductById(const int &productId);

    oatpp::Object<ResponseDto<oatpp::Boolean>> createProduct(const oatpp::Object<ProductDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateProduct(const oatpp::Object<ProductDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteProduct(const int &productId);
};

#endif