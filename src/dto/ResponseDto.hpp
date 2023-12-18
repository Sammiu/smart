#pragma once

#ifndef ResponseDto_hpp
#define ResponseDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

template <class T = oatpp::Void>
class ResponseDto : oatpp::DTO
{
public:
    DTO_INIT(ResponseDto, DTO);

    DTO_FIELD(Boolean, success) = true;
    DTO_FIELD(Int32, statusCode) = 200;
    DTO_FIELD(String, messagge);
    DTO_FIELD(T, data);
};

#include OATPP_CODEGEN_END(DTO)

#endif