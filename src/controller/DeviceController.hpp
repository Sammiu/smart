#ifndef DeviceController_hpp
#define DeviceController_hpp

#include "BaseController.hpp"
#include "DeviceService.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class DeviceController : public BaseController
{
private:
    DeviceService _service;

public:
    DeviceController() {}

    ~DeviceController() {}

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

     ENDPOINT("GET", "/api/device/control", deviceCtl, BODY_DTO(oatpp::Object<CommandDto>, cmdDto))
    {
        auto resDto = _service.deviceControl(cmdDto);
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