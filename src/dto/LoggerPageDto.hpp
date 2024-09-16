#ifndef Logger_Page_Dto_hpp
#define Logger_Page_Dto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "LoggerDto.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoggerPageDto : public oatpp::DTO
{

public:
    DTO_INIT(LoggerPageDto, DTO);

    DTO_FIELD(Int32, total);
    DTO_FIELD(Vector<oatpp::Object<LoggerDto>>, logs);
};

#include OATPP_CODEGEN_END(DTO)
#endif
