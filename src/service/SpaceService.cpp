#include "SpaceService.hpp"

SpaceModel SpaceService::dtoToModel(const Object<SpaceDto> &dto)
{
    SpaceModel spaceM;
    if (dto->id)
        spaceM.id = dto->id;
    if (dto->parentId)
        spaceM.parentId = dto->parentId;
    spaceM.name = dto->name;
    if (dto->description)
        spaceM.description = dto->description;
    return spaceM;
}

Object<SpaceDto> SpaceService::modelToDto(const SpaceModel &model)
{
    Object<SpaceDto> dto = Object<SpaceDto>::createShared();
    dto->id = model.id;
    dto->parentId = model.parentId;
    dto->name = model.name;
    dto->description = model.description;
    dto->createDateTime = model.createDateTime;

    return dto;
}

Object<ResponseDto<Vector<Object<SpaceDto>>>> SpaceService::getSpaces()
{
    auto resDto = ResponseDto<Vector<Object<SpaceDto>>>::createShared();
    auto spaces = _dal.getData();
    if (spaces.size() > 0)
    {
        resDto->data = Vector<Object<SpaceDto>>::createShared();
        for (auto space : spaces)
        {
            auto dto = modelToDto(space);
            resDto->data->push_back(std::move(dto));
        }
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
    auto data = dtoToModel(cdto);
    resDto->success = _dal.insertData(data);
    resDto->data = resDto->success;
    return resDto;
}

Object<ResponseDto<Boolean>> SpaceService::updateSpace(const Object<SpaceDto> &cdto)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    auto data = dtoToModel(cdto);
    resDto->success = _dal.updateData(data);
    resDto->data = resDto->success;
    return resDto;
}

Object<ResponseDto<Boolean>> SpaceService::deleteSpace(const int &spaceId)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.deleteData(spaceId);
    resDto->data = resDto->success;
    return resDto;
}