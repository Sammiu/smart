#ifndef NetworkConfDto_hpp
#define NetworkConfDto_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "NetworkAddressDto.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class NetworkConfDto : public oatpp::DTO
{

public:
    DTO_INIT(NetworkConfDto, DTO);

    DTO_FIELD(String, networkCard);
    DTO_FIELD(Boolean, dhcp);
    DTO_FIELD(String, description);
    DTO_FIELD(oatpp::Vector<oatpp::Object<NetworkAddressDto>>, addresses);
    DTO_FIELD(oatpp::Vector<String>, defGateways);
};

#include OATPP_CODEGEN_END(DTO)
#endif
