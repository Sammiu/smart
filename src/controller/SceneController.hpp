#pragma once

#ifndef Scene_Controller_hpp
#define Scene_Controller_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "SceneService.hpp"
#include "dto/SceneDto.hpp"

using namespace oatpp;
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class SceneController : public oatpp::web::server::api::ApiController
{
private:
    SceneService _service;

public:
    SceneController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~SceneController(){};

public:
    ENDPOINT("GET", "/api/scene/list", getScenes)
    {
        auto resDto = _service.getScenes();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/list/{sceneId}", getScenesWithNotInclude, PATH(Int32, sceneId))
    {
        auto resDto = _service.getScenesWithNotInclude(sceneId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/smart-dev-conf", getSmartDevData)
    {
        auto resDto = _service.getSmartDevData();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/{sceneId}", getSceneById, PATH(Int32, sceneId))
    {
        auto resDto = _service.getSceneById(sceneId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/scene/create", createScene, BODY_DTO(oatpp::Object<SceneDto>, dto))
    {
        auto resDto = _service.createScene(dto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/scene/disable/{sceneId}", disbaleScene, PATH(Int32, sceneId))
    {
        auto resDto = _service.updateStatus(sceneId, false);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/scene/enable/{sceneId}", enableScene, PATH(Int32, sceneId))
    {
        auto resDto = _service.updateStatus(sceneId, true);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/scene/update", updateScene, BODY_DTO(oatpp::Object<SceneDto>, dto))
    {
        auto resDto = _service.updateScene(dto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/scene/delete/{sceneId}", deleteScene, PATH(Int32, sceneId))
    {
        auto resDto = _service.deleteScene(sceneId);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif