#ifndef FeatDefController_hpp
#define FeatDefController_hpp

#include "BaseController.hpp"
#include "FeatDefService.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class FeatDefController : public BaseController
{
private:
    FeatDefService _service;

public:
    FeatDefController() {}

    ~FeatDefController() {}

public:
    ENDPOINT("GET", "/api/feature/{productId}/list", getFeaturesByProduct, PATH(Int32, productId))
    {
        auto resDto = _service.getFeaturesByProduct(productId);
        common::OperationLogger::logFuntionInfo("getFeaturesByProduct", "productId " + productId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/feature/{id}", getFeatureById, PATH(Int32, id))
    {
        auto resDto = _service.getFeatureById(id);
        common::OperationLogger::logFuntionInfo("getFeatureById", "id" + id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/feature/create", createFeature, BODY_DTO(oatpp::Object<FeatDefDto>, dto))
    {
        auto resDto = _service.createFeature(dto);
        common::OperationLogger::logFuntionInfo("createFeature", "name " + dto->name, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/feature/update", updateFeature, BODY_DTO(oatpp::Object<FeatDefDto>, dto))
    {
        auto resDto = _service.updateFeature(dto);
        common::OperationLogger::logFuntionInfo("updateFeature", "id " + dto->id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/feature/delete/{id}", deleteFeature, PATH(Int32, id))
    {
        auto resDto = _service.deleteFeature(id);
        common::OperationLogger::logFuntionInfo("deleteFeature", "id " + id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif