#pragma once

#ifndef DeviceController_hpp
#define DeviceController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "DeviceService.hpp"

using namespace oatpp;
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class DeviceController : public oatpp::web::server::api::ApiController
{
private:
    DeviceService _service;

public:
    DeviceController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}
        
    virtual ~DeviceController(){};

public:
    ENDPOINT("GET", "/api/device/list", getDevices)
    {
        auto resDto = _service.getDevices();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/device/{deviceId}", getDeviceById, PATH(Int32, deviceId))
    {
        auto resDto = _service.getDeviceById(deviceId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

      ENDPOINT("GET", "/api/device/count/{productId}", getDeviceCount, PATH(Int32, productId))
    {
        auto resDto = _service.getDeviceCount(productId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/device/create", createDevice, BODY_DTO(oatpp::Object<DeviceDto>, deviceDto))
    {
        auto resDto = _service.createDevice(deviceDto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/device/update", updateDevice, BODY_DTO(oatpp::Object<DeviceDto>, deviceDto))
    {
        auto resDto = _service.updateDevice(deviceDto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/device/delete/{deviceId}", deleteDevice, PATH(Int32, deviceId))
    {
        auto resDto = _service.deleteDevice(deviceId);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif