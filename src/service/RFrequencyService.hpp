#pragma once

#ifndef RADIO_FREQUENCY_SERVICE_HPP
#define RADIO_FREQUENCY_SERVICE_HPP

#include "dal/DeviceDal.hpp"
#include "dal/FeatDefDal.hpp"
#include "dal/RFrequencyDal.hpp"
#include "ResponseDto.hpp"
#include "RadioFrequencyDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class RFrequencyService
{
private:
    RFrequencyDal _dal;

    RFrequencyModel dtoToModel(const oatpp::Object<RadioFrequencyDto> &dto);

public:
    RFrequencyService() : _dal(RFrequencyDal()){};
    virtual ~RFrequencyService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<RadioFrequencyDto>>>> getRadFraquencyConf(const uint32_t &deviceId);
    oatpp::Object<ResponseDto<Boolean>> saveData(const Vector<oatpp::Object<RadioFrequencyDto>> &conf);
};

#endif