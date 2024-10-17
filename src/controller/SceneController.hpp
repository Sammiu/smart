#ifndef Scene_Controller_hpp
#define Scene_Controller_hpp

#include "BaseController.hpp"
#include "SceneService.hpp"
#include "dto/SceneDto.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class SceneController : public BaseController
{
private:
    SceneService _service;

public:
    SceneController() {}

    ~SceneController() {}

public:
    ENDPOINT("GET", "/api/scene/list", getScenes)
    {
        auto resDto = _service.getScenes();
        common::OperationLogger::logFuntionInfo("getScenes", "all", resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/list/{sceneId}", getScenesWithNotInclude, PATH(Int32, sceneId))
    {
        auto resDto = _service.getScenesWithNotInclude(sceneId);
        common::OperationLogger::logFuntionInfo("getScenesWithNotInclude", "sceneId " + sceneId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/execute/{sceneId}", executeScene, PATH(Int32, sceneId))
    {
        auto resDto = ResponseDto<oatpp::Boolean>::createShared();
        resDto->success = _service.execute(sceneId, "manual_click_trigger");
        common::OperationLogger::logFuntionInfo("executeScene", "sceneId " + sceneId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/smart-dev-conf", getSmartDevData)
    {
        auto resDto = _service.getSmartDevData();
        common::OperationLogger::logFuntionInfo("getSmartDevData", "all", resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/scene/{sceneId}", getSceneById, PATH(Int32, sceneId))
    {
        auto resDto = _service.getSceneById(sceneId);
        common::OperationLogger::logFuntionInfo("getSceneById", "sceneId " + sceneId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/scene/create", createScene, BODY_DTO(oatpp::Object<SceneDto>, dto))
    {
        auto resDto = _service.createScene(dto);
        common::OperationLogger::logFuntionInfo("createScene", "name " + dto->name, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/scene/disable/{sceneId}", disbaleScene, PATH(Int32, sceneId))
    {
        auto resDto = _service.updateStatus(sceneId, false);
        common::OperationLogger::logFuntionInfo("disbaleScene", "sceneId " + sceneId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/scene/enable/{sceneId}", enableScene, PATH(Int32, sceneId))
    {
        auto resDto = _service.updateStatus(sceneId, true);
        common::OperationLogger::logFuntionInfo("enableScene", "sceneId " + sceneId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/scene/update", updateScene, BODY_DTO(oatpp::Object<SceneDto>, dto))
    {
        auto resDto = _service.updateScene(dto);
        common::OperationLogger::logFuntionInfo("updateScene", "sceneId " + dto->id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/scene/delete/{sceneId}", deleteScene, PATH(Int32, sceneId))
    {
        auto resDto = _service.deleteScene(sceneId);
        common::OperationLogger::logFuntionInfo("deleteScene", "sceneId " + sceneId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif