#pragma once

#ifndef NetworkAddressDto_hpp
#define NetworkAddressDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class NetworkAddressDto : public oatpp::DTO
{

public:
    DTO_INIT(NetworkAddressDto, DTO);

    DTO_FIELD(String, ipAddress);
    DTO_FIELD(String, subnetMask);
};

#include OATPP_CODEGEN_END(DTO)
#endif
