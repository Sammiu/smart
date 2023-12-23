#pragma once

#ifndef SpaceController_hpp
#define SpaceController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "../service/SpaceService.hpp"

using namespace oatpp;
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class SpaceController : public oatpp::web::server::api::ApiController
{
private:
    SpaceService _spaceService;

public:
    SpaceController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~SpaceController(){};

public:
    ENDPOINT("GET", "/api/space/list", getSpaces)
    {
        auto resDto = _spaceService.getSpaces();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    // ENDPOINT("GET", "/api/space/{spaceId}", getSpaceById, PATH(Int32, spaceId))
    // {
    //     auto resDto = _spaceService.getSpaceById(spaceId);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("POST", "/api/space/create", createSpace, BODY_DTO(Object<SpaceDto>, dto))
    // {
    //     auto resDto = _spaceService.createSpace(dto);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("PUT", "/api/space/update", updateSpace, BODY_DTO(Object<SpaceDto>, dto))
    // {
    //     auto resDto = _spaceService.updateSpace(dto);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("DELETE", "/api/space/delete/{spaceId}", deleteSpace, PATH(Int32, spaceId))
    // {
    //     auto resDto = _spaceService.deleteSpace(spaceId);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }
};

#include OATPP_CODEGEN_END(ApiController)

#endif