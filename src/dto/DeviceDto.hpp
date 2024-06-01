#pragma once

#ifndef DeviceDto_hpp
#define DeviceDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class DeviceDto : oatpp::DTO
{
public:
    DTO_INIT(DeviceDto, DTO);

    DTO_FIELD(Int32, id) = 0;
    DTO_FIELD(Int32, productId) = 0;
    DTO_FIELD(Int32, spaceId) = 0;
    DTO_FIELD(String, remoteId);
    DTO_FIELD(String, name);
    DTO_FIELD(String, enName);
    DTO_FIELD(String, categoryKey);
    DTO_FIELD(String, productName);
    DTO_FIELD(String, spaceName);
    DTO_FIELD(String, mac);
    DTO_FIELD(Int32, protocol) = 0;
    DTO_FIELD(String, protocolName);
    DTO_FIELD(String, serialNumber);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)

#endif