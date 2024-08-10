#pragma once

#ifndef FeatDefDto_hpp
#define FeatDefDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeatDefDto : public oatpp::DTO
{

public:
    DTO_INIT(FeatDefDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, productId);
    DTO_FIELD(String, name);
    DTO_FIELD(String, identifier);
    DTO_FIELD(String, dataType);
    DTO_FIELD(String, dataTypeName);
    DTO_FIELD(UnorderedFields<String>, dataSpecs);
    DTO_FIELD(List<UnorderedFields<String>>, dataSpecsList);
    DTO_FIELD(String, rwFlag);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
