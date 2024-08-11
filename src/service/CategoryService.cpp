#include "CategoryService.hpp"

dataAccess::CategoryModel CategoryService::dtoToModel(const oatpp::Object<CategoryDto> &dto)
{
    dataAccess::CategoryModel ct;
    if (dto->id)
        ct.id = dto->id;
    ct.name = dto->name;
    ct.key = dto->key;
    if (dto->description)
        ct.description = dto->description;
    return ct;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<CategoryDto>>>> CategoryService::getCategorys()
{
    auto ctsDto = ResponseDto<oatpp::Vector<oatpp::Object<CategoryDto>>>::createShared();
    ctsDto->data = oatpp::Vector<oatpp::Object<CategoryDto>>::createShared();

    auto categorys = _dal.getData();
    for (auto &ct : categorys)
    {
        auto cDto = CategoryDto::createShared();
        cDto->id = ct.id;
        cDto->key = ct.key;
        cDto->name = ct.name;
        cDto->description = ct.description;
        cDto->createDateTime = ct.createDateTime;

        ctsDto->data->push_back(std::move(cDto));
    }
    return ctsDto;
}

oatpp::Object<ResponseDto<oatpp::Object<CategoryDto>>> CategoryService::getCategoryById(const int &categoryId)
{
    auto res_ptr = ResponseDto<oatpp::Object<CategoryDto>>::createShared();
    dataAccess::CategoryModel category;
    bool hasData = _dal.getCategoryById(categoryId, category);

    if (hasData)
    {
        auto ctg_ptr = oatpp::Object<CategoryDto>::createShared();
        ctg_ptr->id = category.id;
        ctg_ptr->key = category.key;
        ctg_ptr->name = category.name;
        ctg_ptr->description = category.description;
        res_ptr->data = ctg_ptr;
    }

    return res_ptr;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> CategoryService::createCategory(const oatpp::Object<CategoryDto> &cdto)
{
    dataAccess::CategoryModel crgModel = dtoToModel(cdto);
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.insertData(crgModel);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> CategoryService::updateCategory(const oatpp::Object<CategoryDto> &cdto)
{
    dataAccess::CategoryModel model = dtoToModel(cdto);
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.updateData(model);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> CategoryService::deleteCategory(const int &categoryId)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.deleteData(categoryId);
    resDto->data = resDto->success;
    return resDto;
}