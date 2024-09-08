#include "RFrequencyService.hpp"

dataAccess::RFrequencyModel RFrequencyService::dtoToModel(const oatpp::Object<RadioFrequencyDto> &dto)
{
    dataAccess::RFrequencyModel model;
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

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<RadioFrequencyDto>>>> RFrequencyService::getRadFraquencyConf(const uint32_t &deviceId)
{
    auto resDto = ResponseDto<oatpp::Vector<oatpp::Object<RadioFrequencyDto>>>::createShared();
    resDto->data = oatpp::Vector<oatpp::Object<RadioFrequencyDto>>::createShared();

    auto confDBData = dataAccess::RFrequencyDal().getConfigByDeviceId(deviceId);
    if (confDBData.empty())
    {
        dataAccess::DeviceDal devDal;
        dataAccess::DeviceModel devItem;
        dataAccess::FeatDefDal _featDal;
        auto exist = devDal.getDeviceById(deviceId, devItem);
        if (exist)
        {
            dataAccess::FeatDefModel feat;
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

oatpp::Object<ResponseDto<oatpp::Boolean>> RFrequencyService::saveData(const oatpp::Vector<oatpp::Object<RadioFrequencyDto>> &conf)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    std::vector<dataAccess::RFrequencyModel> rfs;

    for (auto &rf : *conf)
    {
        auto data = dtoToModel(rf);
        rfs.push_back(std::move(data));
    }
    resDto->success = dataAccess::RFrequencyDal().saveData(rfs);
    resDto->data = resDto->success;
    return resDto;
}

bool RFrequencyService::getConfigByCommand(const std::string &command, dataAccess::RFrequencyModel &rfrequency)
{
    return dataAccess::RFrequencyDal().getConfigByCommand(command, rfrequency);
}