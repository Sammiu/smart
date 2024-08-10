#pragma once

#ifndef SMART_DEVICE_FEAT_DTO_hpp
#define SMART_DEVICE_FEAT_DTO_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SmDevFeatDto : public oatpp::DTO
{

public:
    DTO_INIT(SmDevFeatDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, productId);
    DTO_FIELD(String, identifier);
    DTO_FIELD(String, dataType);
    DTO_FIELD(UnorderedFields<String>, specs);
    DTO_FIELD(UnorderedFields<String>, names);
};

#include OATPP_CODEGEN_END(DTO)
#endif
