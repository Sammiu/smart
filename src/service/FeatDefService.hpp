#pragma once

#ifndef FEAT_DEF_SERVICE_HPP
#define FEAT_DEF_SERVICE_HPP

#include "dal/FeatDefDal.hpp"
#include "dal/DeviceDal.hpp"
#include "ResponseDto.hpp"
#include "FeatDefDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class FeatDefService
{
private:
    FeatDefDal _dal;

    std::unordered_map<std::string, std::string> convertToStdMap(const oatpp::UnorderedMap<oatpp::String, oatpp::String> &oatppMap);
    std::list<std::unordered_map<std::string, std::string>> convertToStdList(const oatpp::List<oatpp::UnorderedFields<String>> &oatppList);
    oatpp::UnorderedMap<oatpp::String, oatpp::String> convertToOatppUnorderedMap(const std::unordered_map<std::string, std::string> &stdMap);
    oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>> convertToOatppList(const std::list<std::unordered_map<std::string, std::string>> &stdList);
    FeatDefModel dtoToModel(const oatpp::Object<FeatDefDto> &dto);

public:
    FeatDefService() : _dal(FeatDefDal()){};
    virtual ~FeatDefService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<FeatDefDto>>>> getFeaturesByProduct(const uint32_t &productId);
    oatpp::Object<ResponseDto<oatpp::Object<FeatDefDto>>> getFeatureById(const uint32_t &Id);

    oatpp::Object<ResponseDto<Boolean>> createFeature(const oatpp::Object<FeatDefDto> &dto);
    oatpp::Object<ResponseDto<Boolean>> updateFeature(const oatpp::Object<FeatDefDto> &dto);
    oatpp::Object<ResponseDto<Boolean>> deleteFeature(const uint32_t &Id);
};

#endif