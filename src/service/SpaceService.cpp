#include "SpaceService.hpp"

dataAccess::SpaceModel SpaceService::dtoToModel(const oatpp::Object<SpaceDto> &dto)
{
    dataAccess::SpaceModel spaceM;
    if (dto->id)
        spaceM.id = dto->id;
    if (dto->parentId)
        spaceM.parentId = dto->parentId;
    spaceM.name = dto->name;
    if (dto->description)
        spaceM.description = dto->description;
    return spaceM;
}

oatpp::Object<SpaceDto> SpaceService::modelToDto(const dataAccess::SpaceModel &model)
{
    auto dto = oatpp::Object<SpaceDto>::createShared();
    dto->id = model.id;
    dto->parentId = model.parentId;
    dto->name = model.name;
    dto->description = model.description;
    dto->createDateTime = model.createDateTime;

    return dto;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<SpaceDto>>>> SpaceService::getSpaces()
{
    auto resDto = ResponseDto<oatpp::Vector<oatpp::Object<SpaceDto>>>::createShared();
    auto spaces = _dal.getData();
    if (spaces.size() > 0)
    {
        resDto->data = oatpp::Vector<oatpp::Object<SpaceDto>>::createShared();
        for (auto space : spaces)
        {
            auto dto = modelToDto(space);
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Object<SpaceDto>>> SpaceService::getSpaceById(const int &spaceId)
{
    dataAccess::SpaceModel space;
    auto resDto = ResponseDto<oatpp::Object<SpaceDto>>::createShared();
    auto hasData = _dal.getSpaceById(spaceId, space);
    if (hasData)
    {
        resDto->data = modelToDto(space);
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SpaceService::createSpace(const oatpp::Object<SpaceDto> &cdto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = _dal.insertData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SpaceService::updateSpace(const oatpp::Object<SpaceDto> &cdto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = _dal.updateData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SpaceService::deleteSpace(const int &spaceId)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.deleteData(spaceId);
    resDto->data = resDto->success;
    return resDto;
}