#ifndef InFraredController_hpp
#define InFraredController_hpp

#include "BaseController.hpp"
#include "BluetoothSender.hpp"
#include "device/WirelessIR.hpp"
#include "InfraredService.hpp"
#include "Constants.hpp"
#include "InfraredDebugDto.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class InfraredController : public BaseController
{
private:
    InfraredService _service;

public:
    InfraredController() {}

    ~InfraredController() {}

public:
    ENDPOINT("GET", "/api/infrared/device/list", getInfraredDevices)
    {
        DeviceService service;
        auto resDto = service.getDevicesByProtocol(smart::global::PROTOCOL_IR);
        common::OperationLogger::logFuntionInfo("getInfraredDevices", "all", resDto->success ? "success" : "failure");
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
            common::OperationLogger::logFuntionInfo("learningCommand", "mac " + mac, "success");
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("learningCommand", "mac " + mac, "failure", e.what());
            resDto->success = false;
            resDto->message = e.what();
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/infrared/debug", debugCommand, BODY_DTO(oatpp::Object<InfraredDebugDto>, dto))
    {
        auto resDto = ResponseDto<Boolean>::createShared();
        try
        {
            std::string packet = util::Converter::hexStringToBytes(dto->command);
            core::BluetoothAction action(dto->mac, packet);
            core::BluetoothSender::getIns().enqueue(action);
            common::OperationLogger::logFuntionInfo("debugCommand", "mac " + dto->mac, "success");
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("debugCommand", "mac " + dto->mac, "failure", e.what());
            resDto->success = false;
            resDto->message = e.what();
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/infrared/batchCreate", batchInsetData, BODY_DTO(oatpp::Vector<oatpp::Object<InfraredDto>>, irs))
    {
        auto resDto = _service.batchInsetData(irs);
        common::OperationLogger::logFuntionInfo("batchInsetData", "count " + irs->size(), resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/infrared/list/{deviceId}", getInfraredData, PATH(oatpp::Int32, deviceId))
    {
        auto resDto = _service.getData(deviceId);
        common::OperationLogger::logFuntionInfo("getInfraredData", "deviceId " + deviceId, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/infrared/delete/{id}", deleteInfrared, PATH(oatpp::Int32, id))
    {
        auto resDto = _service.deleteData(id);
        common::OperationLogger::logFuntionInfo("deleteInfrared", "id " + id, resDto->success ? "success" : "failure");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif