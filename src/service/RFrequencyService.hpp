#ifndef RADIO_FREQUENCY_SERVICE_HPP
#define RADIO_FREQUENCY_SERVICE_HPP

#include "dal/DeviceDal.hpp"
#include "dal/FeatDefDal.hpp"
#include "dal/RFrequencyDal.hpp"
#include "ResponseDto.hpp"
#include "RadioFrequencyDto.hpp"

class RFrequencyService
{
private:
    dataAccess::RFrequencyDal _dal;

    dataAccess::RFrequencyModel dtoToModel(const oatpp::Object<RadioFrequencyDto> &dto);

public:
    RFrequencyService() : _dal(dataAccess::RFrequencyDal()){};
    virtual ~RFrequencyService(){};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<RadioFrequencyDto>>>> getRadFraquencyConf(const uint32_t &deviceId);
    oatpp::Object<ResponseDto<oatpp::Boolean>> saveData(const oatpp::Vector<oatpp::Object<RadioFrequencyDto>> &conf);
};

#endif