#ifndef CategortController_hpp
#define CategortController_hpp

#include "BaseController.hpp"
#include "CategoryService.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class CategoryController : public BaseController
{
private:
    CategoryService _ctService;

public:
    CategoryController() {};

    ~CategoryController() {};

public:
    ENDPOINT("GET", "/api/category/list", getCategorys)
    {
        auto resDto = _ctService.getCategorys();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/category/{categoryId}", getCategoryById, PATH(Int32, categoryId))
    {
        auto resDto = _ctService.getCategoryById(categoryId);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/category/create", createCategory, BODY_DTO(oatpp::Object<CategoryDto>, categoryDto))
    {
        auto resDto = _ctService.createCategory(categoryDto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/category/update", updateCategory, BODY_DTO(oatpp::Object<CategoryDto>, categoryDto))
    {
        auto resDto = _ctService.updateCategory(categoryDto);
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("DELETE", "/api/category/delete/{categoryId}", deleteCategory, PATH(Int32, categoryId))
    {
        auto resDto = _ctService.deleteCategory(categoryId);
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif