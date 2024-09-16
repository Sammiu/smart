#ifndef LoggerDto_hpp
#define LoggerDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoggerDto : public oatpp::DTO
{

public:
    DTO_INIT(LoggerDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, category);
    DTO_FIELD(String, type);
    DTO_FIELD(String, userId);
    DTO_FIELD(String, action);
    DTO_FIELD(String, target);
    DTO_FIELD(String, result);
    DTO_FIELD(String, reason);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
