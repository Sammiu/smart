#pragma once

#ifndef DEVICE_SERVICE_HPP
#define DEVICE_SERVICE_HPP

#include "dal/DeviceDal.hpp"
#include "ResponseDto.hpp"
#include "CommandDto.hpp"
#include "DeviceDto.hpp"

class DeviceService
{
private:
    dataAccess::DeviceModel dtoToModel(const oatpp::Object<DeviceDto> &dto);
    oatpp::Object<DeviceDto> modelToDto(const dataAccess::DeviceModel &model);

public:
    DeviceService() {};
    virtual ~DeviceService() {};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<DeviceDto>>>> getDevices();
    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<DeviceDto>>>> getDevicesByProtocol(const int &protocol);
    oatpp::Object<ResponseDto<oatpp::Object<DeviceDto>>> getDeviceById(const uint32_t &id);
    oatpp::Object<ResponseDto<oatpp::Int32>> getDeviceCount(const uint32_t &productId);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deviceControl(const oatpp::Object<CommandDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> createDevice(const oatpp::Object<DeviceDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateDevice(const oatpp::Object<DeviceDto> &dto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteDevice(const uint32_t &id);
};

#endif