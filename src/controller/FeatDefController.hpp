#pragma once

#ifndef FeatDefController_hpp
#define FeatDefController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "FeatDefService.hpp"

using namespace oatpp;
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class FeatDefController : public oatpp::web::server::api::ApiController
{
private:
    FeatDefService _service;

public:
    FeatDefController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~FeatDefController(){};

public:
    ENDPOINT("GET", "/api/feature/{productId}/list", getFeaturesByProduct, PATH(Int32, productId))
    {
        auto resDto = _service.getFeaturesByProduct(productId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/feature/{id}", getFeatureById, PATH(Int32, id))
    {
        auto resDto = _service.getFeatureById(id);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/feature/create", createFeature, BODY_DTO(oatpp::Object<FeatDefDto>, dto))
    {
        auto resDto = _service.createFeature(dto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/feature/update", updateFeature, BODY_DTO(oatpp::Object<FeatDefDto>, dto))
    {
        auto resDto = _service.updateFeature(dto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/feature/delete/{id}", deleteFeature, PATH(Int32, id))
    {
        auto resDto = _service.deleteFeature(id);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif