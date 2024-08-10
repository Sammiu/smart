#pragma once

#ifndef SMART_DEVICE_DTO_hpp
#define SMART_DEVICE_DTO_hpp


#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SmartDevDto : public oatpp::DTO
{

public:
    DTO_INIT(SmartDevDto, DTO);

    DTO_FIELD(Int32, devId);
    DTO_FIELD(String, devName);
    DTO_FIELD(Int32, categoryId);
    DTO_FIELD(String, categoryName);
    DTO_FIELD(String, categoryKey);
    DTO_FIELD(Int32, productId);
    DTO_FIELD(String, productName);
};

#include OATPP_CODEGEN_END(DTO)
#endif
