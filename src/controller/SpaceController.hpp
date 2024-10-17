#ifndef SpaceController_hpp
#define SpaceController_hpp

#include "BaseController.hpp"
#include "SpaceService.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class SpaceController : public BaseController
{
private:
    SpaceService _spaceService;

public:
    SpaceController() {}

    ~SpaceController() {}

public:
    ENDPOINT("GET", "/api/space/list", getSpaces)
    {
        auto resDto = _spaceService.getSpaces();
        common::OperationLogger::logFuntionInfo("getSpaces", "all", resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/space/{spaceId}", getSpaceById, PATH(Int32, spaceId))
    {
        auto resDto = _spaceService.getSpaceById(spaceId);
        common::OperationLogger::logFuntionInfo("getSpaceById", "spaceId" + spaceId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/space/create", createSpace, BODY_DTO(oatpp::Object<SpaceDto>, dto))
    {
        auto resDto = _spaceService.createSpace(dto);
        common::OperationLogger::logFuntionInfo("createSpace", "name" + dto->name, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/space/update", updateSpace, BODY_DTO(oatpp::Object<SpaceDto>, dto))
    {
        auto resDto = _spaceService.updateSpace(dto);
        common::OperationLogger::logFuntionInfo("updateSpace", "spaceId" + dto->id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/space/delete/{spaceId}", deleteSpace, PATH(Int32, spaceId))
    {
        auto resDto = _spaceService.deleteSpace(spaceId);
        common::OperationLogger::logFuntionInfo("deleteSpace", "spaceId" + spaceId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif