#ifndef REDIO_FREQUENCY_DTO_HPP
#define REDIO_FREQUENCY_DTO_HPP

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class RadioFrequencyDto : public oatpp::DTO
{

public:
    DTO_INIT(RadioFrequencyDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, deviceId);
    DTO_FIELD(String, attr);
    DTO_FIELD(String, name);
    DTO_FIELD(String, command);
    DTO_FIELD(String, desc);
    DTO_FIELD(String, value);
};

#include OATPP_CODEGEN_END(DTO)
#endif
