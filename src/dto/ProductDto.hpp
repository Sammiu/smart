#pragma once

#ifndef ProductDto_hpp
#define ProductDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class ProductDto : public oatpp::DTO
{

public:
    DTO_INIT(ProductDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, categoryId);
    DTO_FIELD(String, categoryName);
    DTO_FIELD(String, name);
    DTO_FIELD(Int32, nodeType);
    DTO_FIELD(String, nodeName);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
