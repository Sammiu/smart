#ifndef ProductController_hpp
#define ProductController_hpp

#include "BaseController.hpp"
#include "ProductService.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class ProductController : public BaseController
{
private:
    ProductService _service;

public:
    ProductController() {}

    ~ProductController() {}

public:
    ENDPOINT("GET", "/api/product/list", getProducts)
    {
        auto resDto = _service.getProducts();
        common::OperationLogger::logFuntionInfo("getProducts", "all", resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/product/{productId}", getProductById, PATH(Int32, productId))
    {
        auto resDto = _service.getProductById(productId);
        common::OperationLogger::logFuntionInfo("getProductById", "productId " + productId, resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/product/create", createProduct, BODY_DTO(oatpp::Object<ProductDto>, dto))
    {
        auto resDto = _service.createProduct(dto);
        common::OperationLogger::logFuntionInfo("createProduct", "name " + dto->name, resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/product/update", updateProduct, BODY_DTO(oatpp::Object<ProductDto>, dto))
    {
        auto resDto = _service.updateProduct(dto);
        common::OperationLogger::logFuntionInfo("updateProduct", "productId " + dto->id, resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/product/delete/{productId}", deleteProduct, PATH(Int32, productId))
    {
        auto resDto = _service.deleteProduct(productId);
        common::OperationLogger::logFuntionInfo("deleteProduct", "productId " + productId, resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif