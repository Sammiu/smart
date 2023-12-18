#pragma once

#ifndef UserController_hpp
#define UserController_hpp

#include <iostream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "../dto/ResponseDto.hpp"
#include "../dto/CategoryDto.hpp"

using namespace std;
#include OATPP_CODEGEN_BEGIN(ApiController)

class UserController : public oatpp::web::server::api::ApiController
{
public:
    UserController(OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper)
    {
    }

private:
    oatpp::String loadFile(const oatpp::String &filepath)
    {
        string filename = *filepath.get();
        return oatpp::String::loadFromFile(filename.c_str());
    }

    inline bool existFile(const string &filename)
    {
        return (access(filename.c_str(), F_OK) != -1);
    }

public:

    // ENDPOINT("GET", "/", root)
    // {
    //     auto resDto = ResponseDto::createShared();
    //     resDto->statusCode = 200;
    //     resDto->messagge = "Hello world!";
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("GET", "*", files, REQUEST(shared_ptr<IncomingRequest>, request))
    // {
    //     auto filePath = request->getPathTail();
    //     OATPP_ASSERT_HTTP(existFile(filePath), Status::CODE_404, "Not found file");
    //     oatpp::String buffer = loadFile(filePath);
    //     return createResponse(Status::CODE_200, buffer);
    // }

    // ENDPOINT("POST", "/user/login", userLigin)
    // {
    // }
};

#include OATPP_CODEGEN_END(ApiController)

#endif