#pragma once

#ifndef ResponseDto_hpp
#define ResponseDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class ResponseDto : public oatpp::DTO
{
public:
    DTO_INIT(ResponseDto, DTO);

    DTO_FIELD(Int32, statusCode);
    DTO_FIELD(String, messagge);
};

#include OATPP_CODEGEN_END(DTO)

#endif