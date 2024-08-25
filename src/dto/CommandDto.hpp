#ifndef CommandDto_hpp
#define CommandDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class CommandDto : oatpp::DTO
{
public:
    DTO_INIT(CommandDto, DTO);

    DTO_FIELD(String, attr) ;
    DTO_FIELD(Int32, value);
    DTO_FIELD(UnorderedFields<Int32>, extra);
};

#include OATPP_CODEGEN_END(DTO)

#endif