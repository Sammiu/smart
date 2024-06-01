#include "ProductService.hpp"
#include "Constants.hpp"

ProductModel ProductService::dtoToModel(const oatpp::Object<ProductDto> &dto)
{
    ProductModel prod;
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

oatpp::Object<ResponseDto<Vector<oatpp::Object<ProductDto>>>> ProductService::getProducts()
{
    auto pds = ResponseDto<Vector<oatpp::Object<ProductDto>>>::createShared();
    pds->data = Vector<oatpp::Object<ProductDto>>::createShared();

    auto products = _dal.getData();
    for (auto &pro : products)
    {
        auto pdto = ProductDto::createShared();
        pdto->id = pro.id;
        pdto->categoryId = pro.categoryId;
        pdto->categoryName = pro.categoryName;
        pdto->name = pro.name;
        pdto->nodeName = smart::utils::nodeTypeMap.at(pro.nodeType);
        pdto->description = pro.description;
        pdto->createDateTime = pro.createDateTime;
        pds->data->push_back(std::move(pdto));
    }
    return pds;
}

oatpp::Object<ResponseDto<oatpp::Object<ProductDto>>> ProductService::getProductById(const int &productId)
{
    auto res_ptr = ResponseDto<oatpp::Object<ProductDto>>::createShared();
    ProductModel product;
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

oatpp::Object<ResponseDto<Boolean>> ProductService::createProduct(const oatpp::Object<ProductDto> &dto)
{
    ProductModel pmodel = dtoToModel(dto);
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.insertData(pmodel);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> ProductService::updateProduct(const oatpp::Object<ProductDto> &dto)
{
    ProductModel model = dtoToModel(dto);
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.updateData(model);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> ProductService::deleteProduct(const int &productId)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.deleteData(productId);
    resDto->data = resDto->success;
    return resDto;
}