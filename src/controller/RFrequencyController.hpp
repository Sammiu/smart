#pragma once

#ifndef RadioFrequencyController_hpp
#define RadioFrequencyController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "DeviceService.hpp"
#include "RFrequencyService.hpp"
#include "Constants.hpp"
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class RFrequencyController : public oatpp::web::server::api::ApiController
{
private:
    RFrequencyService _service;

public:
    RFrequencyController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~RFrequencyController(){};

public:
    ENDPOINT("GET", "/api/radio_frequency/device/list", getRFDevices)
    {
        DeviceService service;
        auto resDto = service.getDevicesByProtocol(smart::utils::PROTOCOL_RF);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/radio_frequency/config/{deviceId}", getRadFraquencyConf, PATH(Int32, deviceId))
    {
        auto resDto = _service.getRadFraquencyConf(deviceId);
        return createDtoResponse(Status::CODE_200, resDto);
    }
    
    ENDPOINT("POST", "/api/radio_frequency/save", saveData, BODY_DTO(Vector<oatpp::Object<RadioFrequencyDto>>, conf))
    {
        auto resDto = _service.saveData(conf);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    // ENDPOINT("GET", "/api/infrared/list/{deviceId}", getInfraredData, PATH(Int32, deviceId))
    // {
    //     auto resDto = _service.getData(deviceId);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("DELETE", "/api/infrared/delete/{id}", deleteData, PATH(Int32, id))
    // {
    //     auto resDto = _service.deleteData(id);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }
};

#include OATPP_CODEGEN_END(ApiController)

#endif