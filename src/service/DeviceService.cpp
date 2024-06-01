#include "DeviceService.hpp"
#include "Constants.hpp"

DeviceModel DeviceService::dtoToModel(const oatpp::Object<DeviceDto> &dto)
{
    DeviceModel model;
    model.id = dto->id;
    model.productId = dto->productId;
    model.spaceId = dto->spaceId;

    if (dto->remoteId)
        model.remoteId = dto->remoteId;

    model.name = dto->name;

    if (dto->name)
        model.name = dto->name;

    if (dto->protocol)
        model.protocol = dto->protocol;

    if (dto->mac)
        model.mac = dto->mac;

    if (dto->serialNumber)
        model.serialNumber = dto->serialNumber;

    if (dto->description)
        model.description = dto->description;

    return model;
}

oatpp::Object<DeviceDto> DeviceService::modelToDto(const DeviceModel &model)
{
    auto dto = oatpp::Object<DeviceDto>::createShared();
    dto->id = model.id;
    dto->productId = model.productId;
    dto->spaceId = model.spaceId;
    dto->categoryKey = model.categoryKey;
    dto->name = model.name;
    dto->productName = model.productName;
    dto->spaceName = model.spaceName;
    dto->protocol = model.protocol;
    dto->protocolName = smart::utils::mapOfProtocolName.at(model.protocol);
    dto->mac = model.mac;
    dto->description = model.description;
    dto->createDateTime = model.createDateTime;
    return dto;
}

oatpp::Object<ResponseDto<Vector<oatpp::Object<DeviceDto>>>> DeviceService::getDevices()
{
    auto resDto = oatpp::Object<ResponseDto<Vector<oatpp::Object<DeviceDto>>>>::createShared();
    auto devices = _dal.getData();
    if (devices.size() > 0)
    {
        resDto->data = Vector<oatpp::Object<DeviceDto>>::createShared();
        for (auto &item : devices)
        {
            auto dto = modelToDto(item);
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<Vector<oatpp::Object<DeviceDto>>>> DeviceService::getDevicesByProtocol(const int &protocol)
{
    auto resDto = oatpp::Object<ResponseDto<Vector<oatpp::Object<DeviceDto>>>>::createShared();
    auto devices = _dal.getDataByProtocol(protocol);
    if (devices.size() > 0)
    {
        resDto->data = Vector<oatpp::Object<DeviceDto>>::createShared();
        for (auto &item : devices)
        {
            auto dto = modelToDto(item);
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Object<DeviceDto>>> DeviceService::getDeviceById(const uint32_t &id)
{
    DeviceModel device;
    auto resDto = ResponseDto<oatpp::Object<DeviceDto>>::createShared();
    auto hasData = _dal.getDeviceById(id, device);
    if (hasData)
    {
        resDto->data = modelToDto(device);
    }
    return resDto;
}

oatpp::Object<ResponseDto<Int32>> DeviceService::getDeviceCount(const uint32_t &productId)
{
    auto resDto = ResponseDto<Int32>::createShared();
    resDto->data = _dal.getDeviceCount(productId);
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> DeviceService::createDevice(const oatpp::Object<DeviceDto> &cdto)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = _dal.insertData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> DeviceService::updateDevice(const oatpp::Object<DeviceDto> &cdto)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = _dal.updateData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> DeviceService::deleteDevice(const uint32_t &id)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.deleteData(id);
    resDto->data = resDto->success;
    return resDto;
}