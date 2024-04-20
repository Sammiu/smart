#pragma once

#ifndef InFraredController_hpp
#define InFraredController_hpp

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "device/WirelessIR.hpp"
#include "CategoryService.hpp"

using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class InfraredController : public oatpp::web::server::api::ApiController
{
private:
    CategoryService _ctService;

public:
    InfraredController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~InfraredController(){};

public:
    // ENDPOINT("GET", "/api/category/list", getCategorys)
    // {
    //     auto resDto = _ctService.getCategorys();
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    ENDPOINT("GET", "/api/infrared/learning/{mac}", learningCommand, PATH(String, mac))
    {
        auto resDto = ResponseDto<String>::createShared();
        try
        {
            device::WirelessIR wir(mac);
            std::string command_data = wir.getLearningCmd();
            resDto->data = command_data;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            resDto->success = false;
            resDto->messagge = e.what();
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }

    // ENDPOINT("POST", "/api/category/create", createCategory, BODY_DTO(oatpp::Object<CategoryDto>, categoryDto))
    // {
    //     auto resDto = _ctService.createCategory(categoryDto);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("PUT", "/api/category/update", updateCategory, BODY_DTO(oatpp::Object<CategoryDto>, categoryDto))
    // {
    //     auto resDto = _ctService.updateCategory(categoryDto);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }

    // ENDPOINT("DELETE", "/api/category/delete/{categoryId}", deleteCategory, PATH(Int32, categoryId))
    // {
    //     auto resDto = _ctService.deleteCategory(categoryId);
    //     return createDtoResponse(Status::CODE_200, resDto);
    // }
};

#include OATPP_CODEGEN_END(ApiController)

#endif