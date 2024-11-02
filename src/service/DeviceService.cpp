#include "DeviceService.hpp"
#include "Constants.hpp"

dataAccess::DeviceModel DeviceService::dtoToModel(const oatpp::Object<DeviceDto> &dto)
{
    dataAccess::DeviceModel model;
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

oatpp::Object<DeviceDto> DeviceService::modelToDto(const dataAccess::DeviceModel &model)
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
    dto->protocolName = smart::global::mapOfProtocolName.at(model.protocol);
    dto->mac = model.mac;
    dto->description = model.description;
    dto->createDateTime = model.createDateTime;
    return dto;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<DeviceDto>>>> DeviceService::getDevices()
{
    auto resDto = oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<DeviceDto>>>>::createShared();
    auto devices = dataAccess::DeviceDal().getData();
    if (devices.size() > 0)
    {
        resDto->data = oatpp::Vector<oatpp::Object<DeviceDto>>::createShared();
        for (auto &item : devices)
        {
            auto dto = modelToDto(item);
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<DeviceDto>>>> DeviceService::getDevicesByProtocol(const int &protocol)
{
    auto resDto = oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<DeviceDto>>>>::createShared();
    auto devices = dataAccess::DeviceDal().getDataByProtocol(protocol);
    if (devices.size() > 0)
    {
        resDto->data = oatpp::Vector<oatpp::Object<DeviceDto>>::createShared();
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
    dataAccess::DeviceModel device;
    auto resDto = ResponseDto<oatpp::Object<DeviceDto>>::createShared();
    auto hasData = dataAccess::DeviceDal().getDeviceById(id, device);
    if (hasData)
    {
        resDto->data = modelToDto(device);
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Int32>> DeviceService::getDeviceCount(const uint32_t &productId)
{
    auto resDto = ResponseDto<oatpp::Int32>::createShared();
    resDto->data = dataAccess::DeviceDal().getDeviceCount(productId);
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> DeviceService::deviceControl(const oatpp::Object<CommandDto> &dto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> DeviceService::createDevice(const oatpp::Object<DeviceDto> &cdto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = dataAccess::DeviceDal().insertData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> DeviceService::updateDevice(const oatpp::Object<DeviceDto> &cdto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = dataAccess::DeviceDal().updateData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> DeviceService::deleteDevice(const uint32_t &id)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = dataAccess::DeviceDal().deleteData(id);
    resDto->data = resDto->success;
    return resDto;
}