#pragma once

#ifndef SPACE_SERVICE_HPP
#define SPACE_SERVICE_HPP

#include "dal/SpaceDal.h"
#include "../dto/ResponseDto.hpp"
#include "../dto/SpaceDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace DataAccess;
using namespace std;

class SpaceService
{
private:
    SpaceDal _dal;

    SpaceModel dtoToModel(const Object<SpaceDto> &dto);
    Object<SpaceDto> modelToDto(const SpaceModel &model);

public:
    SpaceService() : _dal(SpaceDal()){};
    virtual ~SpaceService(){};

    Object<ResponseDto<Vector<Object<SpaceDto>>>> getSpaces();
    Object<ResponseDto<Object<SpaceDto>>> getSpaceById(const int &spaceId);
    Object<ResponseDto<Boolean>> createSpace(const Object<SpaceDto> &cdto);
    Object<ResponseDto<Boolean>> updateSpace(const Object<SpaceDto> &cdto);
    Object<ResponseDto<Boolean>> deleteSpace(const int &spaceId);
};

#endif