#pragma once

#ifndef ProductController_hpp
#define ProductController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "ProductService.hpp"

using namespace oatpp;
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class ProductController : public oatpp::web::server::api::ApiController
{
private:
    ProductService _service;

public:
    ProductController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~ProductController(){};

public:
    ENDPOINT("GET", "/api/product/list", getProducts)
    {
        auto resDto = _service.getProducts();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/product/{productId}", getProductById, PATH(Int32, productId))
    {
        auto resDto = _service.getProductById(productId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/product/create", createProduct, BODY_DTO(oatpp::Object<ProductDto>, dto))
    {
        auto resDto = _service.createProduct(dto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/product/update", updateProduct, BODY_DTO(oatpp::Object<ProductDto>, dto))
    {
        auto resDto = _service.updateProduct(dto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/product/delete/{productId}", deleteProduct, PATH(Int32, productId))
    {
        auto resDto = _service.deleteProduct(productId);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif