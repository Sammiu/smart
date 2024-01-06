#include "CategoryService.hpp"

CategoryModel CategoryService::dtoToModel(const Object<CategoryDto> &dto)
{
    CategoryModel crgModel;
    crgModel.name = dto->name;
    crgModel.type = dto->type;
    if (dto->description)
    {
        crgModel.description = dto->description;
    }

    for (auto it = dto->services->begin(); it != dto->services->end(); it++)
    {
        shared_ptr<CategoryServiceDto> sevDtoPtr = it->getPtr();
        CategoryServiceModel cs;
        cs.name = sevDtoPtr->name;
        cs.value = sevDtoPtr->value;

        if (sevDtoPtr->description)
            cs.description = sevDtoPtr->description;

        cs.permission = sevDtoPtr->permission;
        cs.name = sevDtoPtr->name;

        if (sevDtoPtr->attrs)
        {
            for (auto attrIt = sevDtoPtr->attrs->begin(); attrIt != sevDtoPtr->attrs->end(); attrIt++)
            {
                shared_ptr<CategoryAttrDto> attrDtoPtr = attrIt->getPtr();
                CategoryAttrModel attr;
                attr.label = attrDtoPtr->label;
                attr.name = attrDtoPtr->name;
                attr.value = attrDtoPtr->value;
                attr.minimum = attrDtoPtr->minimum;
                attr.maximum = attrDtoPtr->maximum;

                cs.attrs.push_back(std::move(attr));
            }
        }
        crgModel.services.push_back(std::move(cs));
    }

    return crgModel;
}

Object<ResponseDto<Vector<Object<CategoryDto>>>> CategoryService::getCategorys()
{
    auto ctsDto = ResponseDto<Vector<Object<CategoryDto>>>::createShared();
    ctsDto->data = Vector<Object<CategoryDto>>::createShared();

    auto categorys = _dal.getData();
    for (auto &ct : categorys)
    {
        auto cDto = CategoryDto::createShared();
        cDto->id = ct.id;
        cDto->name = ct.name;
        cDto->type = ct.type;
        cDto->description = ct.description;
        cDto->createDateTime = ct.createDateTime;

        ctsDto->data->push_back(std::move(cDto));
    }
    return ctsDto;
}

Object<ResponseDto<Object<CategoryDto>>> CategoryService::getCategoryById(const int &categoryId)
{
    auto res_ptr = ResponseDto<Object<CategoryDto>>::createShared();
    CategoryModel category;
    bool hasData = _dal.getCategoryById(categoryId, category);

    if (hasData)
    {
        auto ctg_ptr = Object<CategoryDto>::createShared();
        ctg_ptr->id = category.id;
        ctg_ptr->type = category.type;
        ctg_ptr->name = category.name;
        ctg_ptr->description = category.description;
        if (category.services.size() > 0)
        {
            ctg_ptr->services = List<Object<CategoryServiceDto>>::createShared();
            for (const auto &s : category.services)
            {
                auto sevPtr = Object<CategoryServiceDto>::createShared();
                sevPtr->id = s.id;
                sevPtr->categoryId = s.categoryId;
                sevPtr->name = s.name;
                sevPtr->value = s.value;
                sevPtr->description = s.description;
                sevPtr->permission = s.permission;

                if (s.attrs.size() > 0)
                {
                    sevPtr->attrs = List<Object<CategoryAttrDto>>::createShared();
                    for (const auto &attr : s.attrs)
                    {
                        auto attrPtr = Object<CategoryAttrDto>::createShared();
                        attrPtr->id = attr.id;
                        attrPtr->serviceId = attr.serviceId;
                        attrPtr->label = attr.label;
                        attrPtr->name = attr.name;
                        attrPtr->value = attr.value;
                        attrPtr->minimum = attr.minimum;
                        attrPtr->maximum = attr.maximum;
                        sevPtr->attrs->push_back(attrPtr);
                    }
                }
                ctg_ptr->services->push_back(sevPtr);
            }
        }
        res_ptr->data = ctg_ptr;
    }

    return res_ptr;
}

Object<ResponseDto<Boolean>> CategoryService::createCategory(const Object<CategoryDto> &cdto)
{
    CategoryModel crgModel = dtoToModel(cdto);
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.insertData(crgModel);
    resDto->data = resDto->success;
    return resDto;
}

Object<ResponseDto<Boolean>> CategoryService::updateCategory(const Object<CategoryDto> &cdto)
{
    CategoryModel model = dtoToModel(cdto);
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.updateData(model);
    resDto->data = resDto->success;
    return resDto;
}

Object<ResponseDto<Boolean>> CategoryService::deleteCategory(const int &categoryId)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.deleteData(categoryId);
    resDto->data = resDto->success;
    return resDto;
}