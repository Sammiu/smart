#ifndef FEAT_DEF_SERVICE_HPP
#define FEAT_DEF_SERVICE_HPP

#include "dal/FeatDefDal.hpp"
#include "dal/DeviceDal.hpp"
#include "ResponseDto.hpp"
#include "FeatDefDto.hpp"

class FeatDefService
{
private:
    dataAccess::FeatDefDal _dal;

    std::unordered_map<std::string, std::string> convertToStdMap(const oatpp::UnorderedMap<oatpp::String, oatpp::String> &oatppMap);
    std::list<std::unordered_map<std::string, std::string>> convertToStdList(const oatpp::List<oatpp::UnorderedFields<oatpp::String>> &oatppList);
    oatpp::UnorderedMap<oatpp::String, oatpp::String> convertToOatppUnorderedMap(const std::unordered_map<std::string, std::string> &stdMap);
    oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>> convertToOatppList(const std::list<std::unordered_map<std::string, std::string>> &stdList);
    dataAccess::FeatDefModel dtoToModel(const oatpp::Object<FeatDefDto> &dto);

public:
    FeatDefService() : _dal(dataAccess::FeatDefDal()){};
    virtual ~FeatDefService(){};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<FeatDefDto>>>> getFeaturesByProduct(const uint32_t &productId);
    oatpp::Object<ResponseDto<oatpp::Object<FeatDefDto>>> getFeatureById(const uint32_t &Id);

    oatpp::Object<ResponseDto<oatpp::Boolean>> createFeature(const oatpp::Object<FeatDefDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateFeature(const oatpp::Object<FeatDefDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteFeature(const uint32_t &Id);
};

#endif