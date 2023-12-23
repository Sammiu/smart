#pragma once

#ifndef SpaceDto_hpp
#define SpaceDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SpaceDto : oatpp::DTO
{
public:
    DTO_INIT(SpaceDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, parentId);
    DTO_FIELD(Int32, level);
    DTO_FIELD(String, name);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)

#endif