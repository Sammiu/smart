#pragma once

#ifndef SMART_DEVICE_CONFIG_DTO_hpp
#define SMART_DEVICE_CONFIG_DTO_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "SmartDevDto.hpp"
#include "SmDevFeatDto.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SmDevConfigDto : public oatpp::DTO
{

public:
    DTO_INIT(SmDevConfigDto, DTO);

    DTO_FIELD(oatpp::Vector<oatpp::Object<SmartDevDto>>, smartDevices);
    DTO_FIELD(oatpp::Vector<oatpp::Object<SmDevFeatDto>>, smartDevFeats);
};

#include OATPP_CODEGEN_END(DTO)
#endif
