#pragma once

#ifndef CategoryAttrDto_hpp
#define CategoryAttrDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class CategoryAttrDto : public oatpp::DTO
{
public:
    DTO_INIT(CategoryAttrDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, serviceId);
    DTO_FIELD(String, label);
    DTO_FIELD(String, name);
    DTO_FIELD(Int32, value);
    DTO_FIELD(Int32, minimum);
    DTO_FIELD(Int32, maximum);
};

#include OATPP_CODEGEN_END(DTO)

#endif