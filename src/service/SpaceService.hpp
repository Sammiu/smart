#ifndef SPACE_SERVICE_HPP
#define SPACE_SERVICE_HPP

#include "dal/SpaceDal.hpp"
#include "ResponseDto.hpp"
#include "SpaceDto.hpp"

class SpaceService
{
private:
    dataAccess::SpaceDal _dal;

    dataAccess::SpaceModel dtoToModel(const oatpp::Object<SpaceDto> &dto);
    oatpp::Object<SpaceDto> modelToDto(const dataAccess::SpaceModel &model);

public:
    SpaceService() : _dal(dataAccess::SpaceDal()){};
    virtual ~SpaceService(){};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<SpaceDto>>>> getSpaces();
    oatpp::Object<ResponseDto<oatpp::Object<SpaceDto>>> getSpaceById(const int &spaceId);
    oatpp::Object<ResponseDto<oatpp::Boolean>> createSpace(const oatpp::Object<SpaceDto> &cdto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateSpace(const oatpp::Object<SpaceDto> &cdto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteSpace(const int &spaceId);
};

#endif