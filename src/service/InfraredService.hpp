#pragma once

#ifndef INFRARED_SERVICE_HPP
#define INFRARED_SERVICE_HPP

#include "dal/InfraredDal.hpp"
#include "ResponseDto.hpp"
#include "InfraredDto.hpp"

class InfraredService
{
private:
    dataAccess::InfraredDal _dal;

    dataAccess::InfraredModel dtoToModel(const oatpp::Object<InfraredDto> &dto);

public:
    InfraredService() : _dal(dataAccess::InfraredDal()){};
    virtual ~InfraredService(){};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<InfraredDto>>>> getData(const uint32_t &deviceId);
    oatpp::Object<ResponseDto<oatpp::Boolean>> batchInsetData(const oatpp::Vector<oatpp::Object<InfraredDto>> &irs);
    oatpp::Object<ResponseDto<oatpp::Boolean>> insertData(const oatpp::Object<InfraredDto> ir);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteData(const uint32_t &id);
};

#endif