#pragma once

#ifndef InfraredDebugDto_hpp
#define InfraredDebugDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class InfraredDebugDto : public oatpp::DTO
{

public:
    DTO_INIT(InfraredDebugDto, DTO);

    DTO_FIELD(String, mac);
    DTO_FIELD(String, command);
};

#include OATPP_CODEGEN_END(DTO)
#endif
