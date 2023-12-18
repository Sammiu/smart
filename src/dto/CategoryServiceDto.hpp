#pragma once

#ifndef CategoryServiceDto_hpp
#define CategoryServiceDto_hpp

#include "CategoryAttrDto.hpp"

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class CategoryServiceDto : public oatpp::DTO
{
public:
    DTO_INIT(CategoryServiceDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, categoryId);
    DTO_FIELD(String, name);
    DTO_FIELD(String, value);
    DTO_FIELD(String, description);
    DTO_FIELD(Int32, permission);
    DTO_FIELD(String, createDateTime);
    DTO_FIELD(List<Object<CategoryAttrDto>>, attrs);
};

#include OATPP_CODEGEN_END(DTO)

#endif