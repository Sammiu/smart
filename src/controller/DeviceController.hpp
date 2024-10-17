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
        common::OperationLogger::logFuntionInfo("getDevices", "all", resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/device/{deviceId}", getDeviceById, PATH(Int32, deviceId))
    {
        auto resDto = _service.getDeviceById(deviceId);
        common::OperationLogger::logFuntionInfo("getDeviceById", "deviceId " + deviceId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/device/control", deviceCtl, BODY_DTO(oatpp::Object<CommandDto>, cmdDto))
    {
        auto resDto = _service.deviceControl(cmdDto);
        common::OperationLogger::logFuntionInfo("deviceCtl", "deviceId " + cmdDto->attr, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/device/count/{productId}", getDeviceCount, PATH(Int32, productId))
    {
        auto resDto = _service.getDeviceCount(productId);
        common::OperationLogger::logFuntionInfo("getDeviceCount", "productId " + productId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/device/create", createDevice, BODY_DTO(oatpp::Object<DeviceDto>, deviceDto))
    {
        auto resDto = _service.createDevice(deviceDto);
        common::OperationLogger::logFuntionInfo("createDevice", "name " + deviceDto->name, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/device/update", updateDevice, BODY_DTO(oatpp::Object<DeviceDto>, deviceDto))
    {
        auto resDto = _service.updateDevice(deviceDto);
        common::OperationLogger::logFuntionInfo("updateDevice", "deviceId " + deviceDto->id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/device/delete/{deviceId}", deleteDevice, PATH(Int32, deviceId))
    {
        auto resDto = _service.deleteDevice(deviceId);
        common::OperationLogger::logFuntionInfo("deleteDevice", "deviceId " + deviceId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif