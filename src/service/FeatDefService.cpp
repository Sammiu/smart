#include "FeatDefService.hpp"

std::unordered_map<std::string, std::string> FeatDefService::convertToStdMap(const oatpp::UnorderedMap<oatpp::String, oatpp::String> &oatppMap)
{
    std::unordered_map<std::string, std::string> stdMap;
    for (auto &pair : *oatppMap.get())
    {
        stdMap[pair.first->c_str()] = pair.second->c_str();
    }
    return stdMap;
}

std::list<std::unordered_map<std::string, std::string>> FeatDefService::convertToStdList(const oatpp::List<oatpp::UnorderedFields<String>> &oatppList)
{
    std::list<std::unordered_map<std::string, std::string>> stdList;
    for (auto it = oatppList->begin(); it != oatppList->end(); ++it)
    {
        std::unordered_map<std::string, std::string> stdMap = convertToStdMap(*it);
        stdList.push_back(std::move(stdMap));
    }

    return stdList;
}

oatpp::UnorderedMap<oatpp::String, oatpp::String> FeatDefService::convertToOatppUnorderedMap(const std::unordered_map<std::string, std::string> &stdMap)
{
    auto oatppMap = oatpp::UnorderedMap<oatpp::String, oatpp::String>::createShared();
    for (const auto &pair : stdMap)
    {
        auto key = oatpp::String(pair.first.c_str());
        auto value = oatpp::String(pair.second.c_str());
        oatppMap[key] = value;
    }
    return oatppMap;
}

oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>> FeatDefService::convertToOatppList(const std::list<std::unordered_map<std::string, std::string>> &stdList)
{
    auto oatppList = oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>>::createShared();
    for (const auto &stdMap : stdList)
    {
        auto dto = convertToOatppUnorderedMap(stdMap);
        oatppList->push_back(std::move(dto));
    }
    return oatppList;
}

FeatDefModel FeatDefService::dtoToModel(const oatpp::Object<FeatDefDto> &dto)
{
    FeatDefModel feat;
    if (dto->id)
        feat.id = dto->id;
    if (dto->productId)
        feat.productId = dto->productId;
    feat.name = dto->name;
    feat.identifier = dto->identifier;
    feat.dataType = dto->dataType;
    feat.dataTypeName = dto->dataTypeName;
    feat.rwFlag = dto->rwFlag;
    if (dto->dataSpecs)
        feat.dataSpecs = convertToStdMap(dto->dataSpecs);
    if (dto->dataSpecsList)
        feat.dataSpecsList = convertToStdList(dto->dataSpecsList);
    if (dto->description)
        feat.description = dto->description;
    return feat;
}



oatpp::Object<ResponseDto<Vector<oatpp::Object<FeatDefDto>>>> FeatDefService::getFeaturesByProduct(const uint32_t &productId)
{
    auto feats = ResponseDto<Vector<oatpp::Object<FeatDefDto>>>::createShared();
    feats->data = Vector<oatpp::Object<FeatDefDto>>::createShared();

    auto fts = _dal.getDataByProductId(productId);
    for (auto &ft : fts)
    {
        auto dto = FeatDefDto::createShared();
        dto->id = ft.id;
        dto->productId = ft.productId;
        dto->name = ft.name;
        dto->identifier = ft.identifier;
        dto->dataType = ft.dataType;
        dto->dataTypeName = ft.dataTypeName;
        if (ft.dataSpecs.empty())
        {
            dto->dataSpecsList = convertToOatppList(ft.dataSpecsList);
        }
        else
        {
            dto->dataSpecs = convertToOatppUnorderedMap(ft.dataSpecs);
        }
        dto->createDateTime = ft.createDateTime;
        feats->data->push_back(std::move(dto));
    }
    return feats;
}

oatpp::Object<ResponseDto<oatpp::Object<FeatDefDto>>> FeatDefService::getFeatureById(const uint32_t &id)
{
    auto res = ResponseDto<oatpp::Object<FeatDefDto>>::createShared();
    FeatDefModel feat;
    bool hasData = _dal.getDataById(id, feat);

    if (hasData)
    {
        auto fd_ptr = oatpp::Object<FeatDefDto>::createShared();
        fd_ptr->id = feat.id;
        fd_ptr->productId = feat.productId;
        fd_ptr->name = feat.name;
        fd_ptr->identifier = feat.identifier;
        fd_ptr->dataType = feat.dataType;
        fd_ptr->dataTypeName = feat.dataTypeName;
        if (feat.dataSpecs.empty())
        {
            fd_ptr->dataSpecsList = convertToOatppList(feat.dataSpecsList);
        }
        else
        {
            fd_ptr->dataSpecs = convertToOatppUnorderedMap(feat.dataSpecs);
        }
        fd_ptr->rwFlag = feat.rwFlag;
        fd_ptr->description = feat.description;
        res->data = fd_ptr;
    }

    return res;
}

oatpp::Object<ResponseDto<Boolean>> FeatDefService::createFeature(const oatpp::Object<FeatDefDto> &dto)
{
    FeatDefModel feat = dtoToModel(dto);
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.insertData(feat);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> FeatDefService::updateFeature(const oatpp::Object<FeatDefDto> &dto)
{
    FeatDefModel feat = dtoToModel(dto);
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.updateData(feat);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> FeatDefService::deleteFeature(const uint32_t &id)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    resDto->success = _dal.deleteData(id);
    resDto->data = resDto->success;
    return resDto;
}