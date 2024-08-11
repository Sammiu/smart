#ifndef Base_Controller_hpp
#define Base_Controller_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class BaseController : public oatpp::web::server::api::ApiController
{
public:
    BaseController(OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}
        
     ~BaseController(){};
};

#include OATPP_CODEGEN_END(ApiController)

#endif