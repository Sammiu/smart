#include "RFrequencyService.hpp"

RFrequencyModel RFrequencyService::dtoToModel(const oatpp::Object<RadioFrequencyDto> &dto)
{
    RFrequencyModel model;
    if (dto->id)
        model.id = dto->id;
    if (dto->deviceId)
        model.deviceId = dto->deviceId;
    if (dto->name)
        model.name = dto->name;
    if (dto->value)
        model.value = dto->value;
    if (dto->command)
        model.command = dto->command;
    if (dto->desc)
        model.desc = dto->desc;

    return model;
}

oatpp::Object<ResponseDto<Vector<oatpp::Object<RadioFrequencyDto>>>> RFrequencyService::getRadFraquencyConf(const uint32_t &deviceId)
{
    auto resDto = ResponseDto<Vector<oatpp::Object<RadioFrequencyDto>>>::createShared();
    resDto->data = Vector<oatpp::Object<RadioFrequencyDto>>::createShared();

    auto confDBData = _dal.getConfigByDeviceId(deviceId);
    if (confDBData.empty())
    {
        DeviceDal devDal;
        DeviceModel devItem;
        FeatDefDal _featDal;
        auto exist = devDal.getDeviceById(deviceId, devItem);
        if (exist)
        {
            FeatDefModel feat;
            if (_featDal.getButton(devItem.productId, feat))
            {
                for (auto &spec : feat.dataSpecsList)
                {
                    auto dto = oatpp::Object<RadioFrequencyDto>::createShared();
                    dto->deviceId = deviceId;
                    dto->name = spec["label"];
                    dto->value = spec["name"];
                    resDto->data->push_back(std::move(dto));
                }
            }
        }
    }
    else
    {
        for (auto &item : confDBData)
        {
            auto dto = oatpp::Object<RadioFrequencyDto>::createShared();
            dto->id = item.id;
            dto->deviceId = item.deviceId;
            dto->name = item.name;
            dto->value = item.value;
            dto->command = item.command;
            dto->desc = item.desc;
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<Boolean>> RFrequencyService::saveData(const Vector<oatpp::Object<RadioFrequencyDto>> &conf)
{
    auto resDto = ResponseDto<Boolean>::createShared();
    vector<RFrequencyModel> rfs;

    for (auto &rf : *conf)
    {
        auto data = dtoToModel(rf);
        rfs.push_back(std::move(data));
    }
    resDto->success = _dal.saveData(rfs);
    resDto->data = resDto->success;
    return resDto;
}

// RFrequencyModel RFrequencyCService::dtoToModel(const oatpp::Object<RFrequencyModel> &dto)
// {
//     RFrequencyModel model;

//     if (dto->id)
//         model.id = dto->id;

//     if (dto->deviceId)
//         model.deviceId = dto->deviceId;

//     if (dto->ctlAttr)
//         model.ctlAttr = dto->ctlAttr;

//     if (dto->ctlAttrDesc)
//         model.ctlAttrDesc = dto->ctlAttrDesc;

//     if (dto->ctlAttrValue)
//         model.ctlAttrValue = dto->ctlAttrValue;

//     if (dto->command)
//         model.command = dto->command;

//     return model;
// }

// oatpp::Object<ResponseDto<Vector<oatpp::Object<InfraredDto>>>> RFrequencyCService::getData(const uint32_t &deviceId)
// {
//     auto resDto = oatpp::Object<ResponseDto<Vector<oatpp::Object<InfraredDto>>>>::createShared();
//     auto irs = _dal.getData(deviceId);
//     if (irs.size() > 0)
//     {
//         resDto->data = Vector<oatpp::Object<InfraredDto>>::createShared();
//         for (auto &ir : irs)
//         {
//             auto dto = InfraredDto::createShared();
//             dto->id = ir.id;
//             dto->deviceId = ir.deviceId;
//             dto->ctlAttr = ir.ctlAttr;
//             dto->ctlAttrDesc = ir.ctlAttrDesc;
//             dto->ctlAttrValue = ir.ctlAttrValue;
//             dto->command = ir.command;
//             dto->createTime = ir.createTime;
//             resDto->data->push_back(std::move(dto));
//         }
//     }
//     return resDto;
// }

// oatpp::Object<ResponseDto<Boolean>> InfraredService::batchInsetData(const Vector<oatpp::Object<InfraredDto>> &irs)
// {
//     auto resDto = ResponseDto<Boolean>::createShared();
//     vector<InfraredModel> vecIR;

//     for (auto &ir : *irs)
//     {
//         auto data = dtoToModel(ir);
//         vecIR.push_back(std::move(data));
//     }
//     resDto->success = _dal.batchInsetData(vecIR);
//     resDto->data = resDto->success;
//     return resDto;
// }

// oatpp::Object<ResponseDto<Boolean>> InfraredService::insertData(const oatpp::Object<InfraredDto> ir)
// {
//     auto resDto = ResponseDto<Boolean>::createShared();
//     auto data = dtoToModel(ir);
//     resDto->success = _dal.insertData(data);
//     resDto->data = resDto->success;
//     return resDto;
// }

// oatpp::Object<ResponseDto<Boolean>> InfraredService::deleteData(const uint32_t &id)
// {
//     auto resDto = ResponseDto<Boolean>::createShared();
//     resDto->success = _dal.deleteData(id);
//     resDto->data = resDto->success;
//     return resDto;
// }