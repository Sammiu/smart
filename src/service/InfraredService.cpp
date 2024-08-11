#include "InfraredService.hpp"
 
dataAccess::InfraredModel InfraredService::dtoToModel(const oatpp::Object<InfraredDto> &dto)
{
    dataAccess::InfraredModel model;

    if (dto->id)
        model.id = dto->id;

    if (dto->deviceId)
        model.deviceId = dto->deviceId;

    if (dto->ctlAttr)
        model.ctlAttr = dto->ctlAttr;

    if (dto->ctlAttrDesc)
        model.ctlAttrDesc = dto->ctlAttrDesc;

    if (dto->ctlAttrValue)
        model.ctlAttrValue = dto->ctlAttrValue;

    if (dto->command)
        model.command = dto->command;

    return model;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<InfraredDto>>>> InfraredService::getData(const uint32_t &deviceId)
{
    auto resDto = oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<InfraredDto>>>>::createShared();
    auto irs = _dal.getData(deviceId);
    if (irs.size() > 0)
    {
        resDto->data = oatpp::Vector<oatpp::Object<InfraredDto>>::createShared();
        for (auto &ir : irs)
        {
            auto dto = InfraredDto::createShared();
            dto->id = ir.id;
            dto->deviceId = ir.deviceId;
            dto->ctlAttr = ir.ctlAttr;
            dto->ctlAttrDesc = ir.ctlAttrDesc;
            dto->ctlAttrValue = ir.ctlAttrValue;
            dto->command = ir.command;
            dto->createTime = ir.createTime;
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> InfraredService::batchInsetData(const oatpp::Vector<oatpp::Object<InfraredDto>> &irs)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    std::vector<dataAccess::InfraredModel> vecIR;

    for (auto &ir : *irs)
    {
        auto data = dtoToModel(ir);
        vecIR.push_back(std::move(data));
    }
    resDto->success = _dal.batchInsetData(vecIR);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> InfraredService::insertData(const oatpp::Object<InfraredDto> ir)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(ir);
    resDto->success = _dal.insertData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> InfraredService::deleteData(const uint32_t &id)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = _dal.deleteData(id);
    resDto->data = resDto->success;
    return resDto;
}