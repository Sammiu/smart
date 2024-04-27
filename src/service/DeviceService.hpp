#pragma once

#ifndef DEVICE_SERVICE_HPP
#define DEVICE_SERVICE_HPP

#include "dal/DeviceDal.hpp"
#include "ResponseDto.hpp"
#include "DeviceDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace dataAccess;
using namespace std;

class DeviceService
{
private:
    DeviceDal _dal;

    DeviceModel dtoToModel(const oatpp::Object<DeviceDto> &dto);
    oatpp::Object<DeviceDto> modelToDto(const DeviceModel &model);

public:
    DeviceService() : _dal(DeviceDal()){};
    virtual ~DeviceService(){};

    oatpp::Object<ResponseDto<Vector<oatpp::Object<DeviceDto>>>> getDevices();
    oatpp::Object<ResponseDto<Vector<oatpp::Object<DeviceDto>>>> getDevicesByProtocol(const int &protocol);
    oatpp::Object<ResponseDto<oatpp::Object<DeviceDto>>> getDeviceById(const uint32_t &id);
    oatpp::Object<ResponseDto<Int32>> getDeviceCount(const uint32_t &productId);
    oatpp::Object<ResponseDto<Boolean>> createDevice(const oatpp::Object<DeviceDto> &dto);
    oatpp::Object<ResponseDto<Boolean>> updateDevice(const oatpp::Object<DeviceDto> &dto);
    oatpp::Object<ResponseDto<Boolean>> deleteDevice(const uint32_t &id);
};

#endif