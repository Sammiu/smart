#pragma once

#ifndef InfraredDto_hpp
#define InfraredDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class InfraredDto : public oatpp::DTO
{

public:
    DTO_INIT(InfraredDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, deviceId);
    DTO_FIELD(String, ctlAttr);
    DTO_FIELD(String, ctlAttrDesc);
    DTO_FIELD(String, ctlAttrValue);
    DTO_FIELD(String, command);
    DTO_FIELD(String, createTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
