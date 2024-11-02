#include "ProductService.hpp"
#include "Constants.hpp"

dataAccess::ProductModel ProductService::dtoToModel(const oatpp::Object<ProductDto> &dto)
{
    dataAccess::ProductModel prod;
    if (dto->id)
        prod.id = dto->id;
    if (dto->categoryId)
        prod.categoryId = dto->categoryId;
    prod.name = dto->name;
    prod.nodeType = dto->nodeType;
    if (dto->description)
        prod.description = dto->description;
    return prod;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<ProductDto>>>> ProductService::getProducts()
{
    auto pds = ResponseDto<oatpp::Vector<oatpp::Object<ProductDto>>>::createShared();
    pds->data = oatpp::Vector<oatpp::Object<ProductDto>>::createShared();

    auto products = _dal.getData();
    for (auto &pro : products)
    {
        auto pdto = ProductDto::createShared();
        pdto->id = pro.id;
        pdto->categoryId = pro.categoryId;
        pdto->categoryName = pro.categoryName;
        pdto->name = pro.name;
        pdto->nodeName = smart::global::nodeTypeMap.at(pro.nodeType);
        pdto->description = pro.description;
        pdto->createDateTime = pro.createDateTime;
        pds->data->push_back(std::move(pdto));
    }
    return pds;
}

oatpp::Object<ResponseDto<oatpp::Object<ProductDto>>> ProductService::getProductById(const int &productId)
{
    auto res_ptr = ResponseDto<oatpp::Object<ProductDto>>::createShared();
    dataAccess::ProductModel product;
    bool hasData = _dal.getDataById(productId, product);

    if (hasData)
    {
        auto prod_ptr = oatpp::Object<ProductDto>::createShared();
        prod_ptr->id = product.id;
        prod_ptr->categoryId = product.categoryId;
        prod_ptr->name = product.name;
        prod_ptr->nodeType = product.nodeType;
        prod_ptr->description = product.description;
        res_ptr->data = prod_ptr;
    }

    return res_ptr;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> ProductService::createProduct(const oatpp::Object<ProductDto> &dto)
{
    dataAccess::ProductModel pmodel = dtoToModel(dto);
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.insertData(pmodel);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> ProductService::updateProduct(const oatpp::Object<ProductDto> &dto)
{
    dataAccess::ProductModel model = dtoToModel(dto);
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.updateData(model);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> ProductService::deleteProduct(const int &productId)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.deleteData(productId);
    resDto->data = resDto->success;
    return resDto;
}