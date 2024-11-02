#ifndef Radio_Frequency_Controller_hpp
#define Radio_Frequency_Controller_hpp

#include "BaseController.hpp"
#include "DeviceService.hpp"
#include "RFrequencyService.hpp"
#include "Constants.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class RFrequencyController : public BaseController
{
private:
    RFrequencyService _service;

public:
    RFrequencyController() {}

    ~RFrequencyController() {}

public:
    ENDPOINT("GET", "/api/radio_frequency/device/list", getRFDevices)
    {
        DeviceService service;
        auto resDto = service.getDevicesByProtocol(smart::global::PROTOCOL_RF);
        common::OperationLogger::logFuntionInfo("getRFDevices", "all", resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/radio_frequency/config/{deviceId}", getRadFraquencyConf, PATH(Int32, deviceId))
    {
        auto resDto = _service.getRadFraquencyConf(deviceId);
        common::OperationLogger::logFuntionInfo("getRadFraquencyConf", "deviceId " + deviceId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/radio_frequency/save", saveData, BODY_DTO(oatpp::Vector<oatpp::Object<RadioFrequencyDto>>, conf))
    {
        auto resDto = _service.saveData(conf);
        common::OperationLogger::logFuntionInfo("saveData", "count " + conf->size(), resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif