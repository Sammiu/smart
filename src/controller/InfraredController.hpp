#pragma once

#ifndef InFraredController_hpp
#define InFraredController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "device/WirelessIR.hpp"
#include "InfraredService.hpp"
#include "Constants.hpp"
#include "InfraredDebugDto.hpp"

using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class InfraredController : public oatpp::web::server::api::ApiController
{
private:
    InfraredService _service;

public:
    InfraredController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~InfraredController(){};

public:
    ENDPOINT("GET", "/api/infrared/device/list", getInfraredDevices)
    {
        DeviceService service;
        auto resDto = service.getDevicesByProtocol(smart::utils::PROTOCOL_IR);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/infrared/learning/{mac}", learningCommand, PATH(String, mac))
    {
        auto resDto = ResponseDto<String>::createShared();
        try
        {
            device::WirelessIR wir(mac);
            std::string command_data = wir.getLearningCmd();
            resDto->data = command_data;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            resDto->success = false;
            resDto->messagge = e.what();
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/infrared/debug", debugCommand, BODY_DTO(oatpp::Object<InfraredDebugDto>, dto))
    {
        auto resDto = ResponseDto<Boolean>::createShared();
        try
        {
            device::WirelessIR wir(dto->mac);
            resDto->data = wir.debugCommand(dto->command);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            resDto->success = false;
            resDto->messagge = e.what();
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/infrared/batchCreate", batchInsetData, BODY_DTO(Vector<oatpp::Object<InfraredDto>>, irs))
    {
        auto resDto = _service.batchInsetData(irs);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/infrared/list/{deviceId}", getInfraredData, PATH(Int32, deviceId))
    {
        auto resDto = _service.getData(deviceId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/infrared/delete/{id}", deleteData, PATH(Int32, id))
    {
        auto resDto = _service.deleteData(id);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif