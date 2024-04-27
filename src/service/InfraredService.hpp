#pragma once

#ifndef INFRARED_SERVICE_HPP
#define INFRARED_SERVICE_HPP

#include "dal/InfraredDal.hpp"
#include "ResponseDto.hpp"
#include "InfraredDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class InfraredService
{
private:
    InfraredDal _dal;

    InfraredModel dtoToModel(const oatpp::Object<InfraredDto> &dto);

public:
    InfraredService() : _dal(InfraredDal()){};
    virtual ~InfraredService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<InfraredDto>>>> getData(const uint32_t &deviceId);
    oatpp::Object<ResponseDto<Boolean>> batchInsetData(const Vector<oatpp::Object<InfraredDto>> &irs);
    oatpp::Object<ResponseDto<Boolean>> insertData(const oatpp::Object<InfraredDto> ir);
    oatpp::Object<ResponseDto<Boolean>> deleteData(const uint32_t &id);
};

#endif