#include "SpaceService.hpp"

SpaceModel SpaceService::dtoToModel(const Object<SpaceDto> &dto)
{
    SpaceModel spaceM;
    spaceM.id = dto->id;
    spaceM.parentId = dto->parentId;
    spaceM.level = dto->level;
    spaceM.name = dto->name;
    spaceM.description = dto->description;
    spaceM.createDateTime = dto->createDateTime;
    return spaceM;
}

Object<SpaceDto> SpaceService::modelToDto(const SpaceModel &model)
{
    Object<SpaceDto> dto = Object<SpaceDto>::createShared();
    dto->id = model.id;
    dto->parentId = model.parentId;
    dto->level = model.level;
    dto->name = model.name;
    dto->description = model.description;
    dto->createDateTime = model.createDateTime;

    return dto;
}

Object<ResponseDto<Vector<Object<SpaceDto>>>> SpaceService::getSpaces()
{
    auto resDto = ResponseDto<Vector<Object<SpaceDto>>>::createShared();
    auto spaces = _dal.getData();
    for (auto &space : spaces)
    {
        auto dto = modelToDto(space);
        resDto->data->push_back(dto);
    }
    return resDto;
}

Object<ResponseDto<Object<SpaceDto>>> SpaceService::getSpaceById(const int &spaceId)
{
    SpaceModel space;
    auto resDto = ResponseDto<Object<SpaceDto>>::createShared();
    auto hasData = _dal.getSpaceById(spaceId, space);
    if (hasData)
    {
        resDto->data = modelToDto(space);
    }
    return resDto;
}

Object<ResponseDto<Boolean>> SpaceService::createSpace(const Object<SpaceDto> &cdto)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->data = resDto->success;
    return resDto;
}

Object<ResponseDto<Boolean>> SpaceService::updateSpace(const Object<SpaceDto> &cdto)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->data = resDto->success;
    return resDto;
}

Object<ResponseDto<Boolean>> SpaceService::deleteSpace(const int &spaceId)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->data = resDto->success;
    return resDto;
}