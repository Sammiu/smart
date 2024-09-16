#ifndef LogController_hpp
#define LogController_hpp

#include "BaseController.hpp"
#include "LoggerService.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class LoggerController : public BaseController
{

public:
    LoggerController() {};

    ~LoggerController() {};

public:
    ENDPOINT("GET", "/api/log/list/{offset}/{limit}", getLogs, PATH(UInt32, offset), PATH(UInt32, limit), QUERY(String, type), QUERY(Int32, category))
    {
        auto resDto = LoggerService().getLogs(offset, limit, category, type);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif