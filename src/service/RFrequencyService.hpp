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
    dataAccess::RFrequencyModel dtoToModel(const oatpp::Object<RadioFrequencyDto> &dto);

public:
    RFrequencyService() {};
    virtual ~RFrequencyService() {};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<RadioFrequencyDto>>>> getRadFraquencyConf(const uint32_t &deviceId);
    oatpp::Object<ResponseDto<oatpp::Boolean>> saveData(const oatpp::Vector<oatpp::Object<RadioFrequencyDto>> &conf);

    bool getConfigByCommand(const std::string &command, dataAccess::RFrequencyModel &rfrequency);
};

#endif