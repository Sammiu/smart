#pragma once

#ifndef SPACE_SERVICE_HPP
#define SPACE_SERVICE_HPP

#include "dal/SpaceDal.hpp"
#include "ResponseDto.hpp"
#include "SpaceDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class SpaceService
{
private:
    SpaceDal _dal;

    SpaceModel dtoToModel(const oatpp::Object<SpaceDto> &dto);
    oatpp::Object<SpaceDto> modelToDto(const SpaceModel &model);

public:
    SpaceService() : _dal(SpaceDal()){};
    virtual ~SpaceService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<SpaceDto>>>> getSpaces();
    oatpp::Object<ResponseDto<oatpp::Object<SpaceDto>>> getSpaceById(const int &spaceId);
    oatpp::Object<ResponseDto<Boolean>> createSpace(const oatpp::Object<SpaceDto> &cdto);
    oatpp::Object<ResponseDto<Boolean>> updateSpace(const oatpp::Object<SpaceDto> &cdto);
    oatpp::Object<ResponseDto<Boolean>> deleteSpace(const int &spaceId);
};

#endif