#pragma once

#ifndef CategoryDto_hpp
#define CategoryDto_hpp

#include "ResponseDto.hpp"
#include "CategoryServiceDto.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class CategoryDto : public oatpp::DTO
{

public:
    DTO_INIT(CategoryDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, type);
    DTO_FIELD(String, name);
    DTO_FIELD(String, description);
    DTO_FIELD(List<Object<CategoryServiceDto>>, services);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
