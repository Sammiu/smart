#pragma once

#ifndef CategoryDto_hpp
#define CategoryDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class CategoryDto : public oatpp::DTO
{

public:
    DTO_INIT(CategoryDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(String, key);
    DTO_FIELD(String, name);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
