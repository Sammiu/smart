#include "DeviceService.hpp"
#include "Constants.hpp"

DeviceModel DeviceService::dtoToModel(const oatpp::Object<DeviceDto> &dto)
{
    DeviceModel model;
    model.id = dto->id;
    model.categoryId = dto->categoryId;
    model.spaceId = dto->spaceId;

    if (dto->remoteId)
        model.remoteId = dto->remoteId;
    else
        model.remoteId = "122121";

    model.name = dto->name;
    model.mac = dto->mac;
    model.protocol = dto->protocol;
    model.sort = dto->sort;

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
    dto->categoryId = model.categoryId;
    dto->spaceId = model.spaceId;
    dto->remoteId = model.remoteId;
    dto->name = model.name;
    dto->cName = model.cName;
    dto->sName = model.sName;
    dto->pName = smart::utils::mapOfProtocolName.at(model.protocol);
    dto->mac = model.mac;
    dto->protocol = model.protocol;
    dto->sort = model.sort;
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