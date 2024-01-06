#pragma once

#ifndef DEVICE_SERVICE_HPP
#define DEVICE_SERVICE_HPP

#include "dal/DeviceDal.h"
#include "../dto/ResponseDto.hpp"
#include "../dto/DeviceDto.hpp"

#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/Types.hpp"

using namespace oatpp;
using namespace DataAccess;
using namespace std;

class DeviceService
{
private:
    DeviceDal _dal;
  
    
    DeviceModel dtoToModel(const Object<DeviceDto> &dto);
    Object<DeviceDto> modelToDto(const DeviceModel &model);

public:
    DeviceService() : _dal(DeviceDal()){};
    virtual ~DeviceService(){};

    Object<ResponseDto<Vector<Object<DeviceDto>>>> getDevices();
    Object<ResponseDto<Object<DeviceDto>>> getDeviceById(const uint32_t &id);
    Object<ResponseDto<Boolean>> createDevice(const Object<DeviceDto> &cdto);
    Object<ResponseDto<Boolean>> updateDevice(const Object<DeviceDto> &cdto);
    Object<ResponseDto<Boolean>> deleteDevice(const uint32_t &id);
};

#endif