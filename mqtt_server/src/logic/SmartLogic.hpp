#ifndef DEVICE_LOGIC_HPP
#define DEVICE_LOGIC_HPP

#include "BluetoothSender.hpp"
#include "dal/FeatDefDal.hpp"
#include "dal/InfraredDal.hpp"
#include "dal/DeviceDal.hpp"
#include "dto/DeviceDto.hpp"
#include "dto/KeyLogDto.hpp"
#include "dal/PanelKeyLogDal.hpp"
#include "dal/FeatDefDal.hpp"
#include <vector>
#include <sstream>

namespace logic
{
    class SmartLogic
    {
    public:
        SmartLogic(/* args */) {};
        ~SmartLogic() {};

        std::vector<rpcDto::DeviceDto> getDevices()
        {
            dataAccess::FeatDefDal featDal;
            std::vector<rpcDto::DeviceDto> devices;
            std::vector<dataAccess::DeviceModel> models = dataAccess::DeviceDal().getData();
            for (const auto &item : models)
            {
                rpcDto::DeviceDto dev;
                dev.id = item.id;
                dev.productId = item.productId;
                dev.spaceId = item.spaceId;
                dev.sName = item.spaceName;
                dev.name = item.name;
                dev.protocol = item.protocol;
                dev.mac = item.mac;
                dev.categoryKey = item.categoryKey;
                dev.createTime = item.createDateTime;

                auto feats = featDal.getDataByProductId(item.productId);
                for (auto &feat : feats)
                {
                    if (feat.dataSpecs.empty())
                    {
                        std::unordered_map<std::string, std::string> spec;
                        for (auto &map : feat.dataSpecsList)
                        {
                            auto key = map["name"];
                            spec[key] = map["value"];
                        }
                        dev.specs[feat.identifier] = spec;
                    }
                    else
                    {
                        dev.specs[feat.identifier] = feat.dataSpecs;
                    }
                }
                devices.push_back(dev);
            }
            return devices;
        }

        bool control(const int &devId, const std::string ctrlKey)
        {
            dataAccess::DeviceModel device;
            if (dataAccess::DeviceDal().getDeviceById(devId, device))
            {
                std::string command = dataAccess::InfraredDal().getCommand(devId, ctrlKey);
                if (!device.mac.empty() && !command.empty())
                {
                    auto packet = hexStringToBytes(command);
                    core::BluetoothAction action(device.mac, packet);
                    core::BluetoothSender::getIns().enqueue(action);
                    std::cout << "device control success" << std::endl;
                }
            }

            return true;
        }

        std::vector<rpcDto::KeyLogDto> getPanelLatestKeyLog(const int &deviceId)
        {
            std::vector<rpcDto::KeyLogDto> keyLogs;
            auto data = dataAccess::PanelKeyLogDal().getLatestData(deviceId);
            for (const auto &item : data)
            {
                rpcDto::KeyLogDto keyLog;
                keyLog.id = item.id;
                keyLog.thingId = item.thingId;
                keyLog.attr = item.attr;
                keyLog.number = item.number;
                keyLog.dateTime = item.dateTime;
                keyLogs.push_back(keyLog);
            }
            return keyLogs;
        }

        // 根据设备ID、页面大小、最后ID和限制日期获取面板按键日志分页数据
        rpcDto::PageDataDto<rpcDto::KeyLogDto> getPanelKeyLogPagination(const int &deviceId,
                                                                        const int &pageSize,
                                                                        const int &lastId,
                                                                        const std::string &limitDate)
        {
            // 初始化下一个最后ID
            int nextLastId = lastId;
            // 初始化日志数据
            std::vector<rpcDto::KeyLogDto> logs;
            // 创建面板按键日志数据访问层对象
            dataAccess::PanelKeyLogDal dal;
            // 获取日志数据
            auto logData = dal.getData(deviceId, pageSize, lastId, limitDate);
            // 遍历日志数据
            for (const auto &item : logData)
            {
                // 创建日志对象
                rpcDto::KeyLogDto log;
                // 设置日志对象的属性
                log.id = item.id;
                log.thingId = item.thingId;
                log.number = item.number;
                log.attr = item.attr;
                log.dateTime = item.dateTime;
                // 将日志对象添加到日志数据中
                logs.push_back(log);
            }

            // 获取总日志数
            auto totalCount = dal.getTotalCount(deviceId, nextLastId, limitDate);

            // 如果日志数据不为空
            if (!logData.empty())
            {
                // 获取最后一个日志对象
                auto lastItem = std::prev(logData.end());
                // 设置下一个最后ID为最后一个日志对象的ID
                nextLastId = lastItem->id;
            }
            // 返回分页数据
            return rpcDto::PageDataDto<rpcDto::KeyLogDto>(totalCount - logData.size() == 0, nextLastId, logs);
        }

        std::string hexStringToBytes(const std::string &hexString)
        {
            std::istringstream iss(hexString);
            std::string token;
            std::vector<unsigned char> bytes;

            while (iss >> std::setw(2) >> token)
            {
                unsigned char byte = std::stoi(token, nullptr, 16);
                bytes.push_back(byte);
            }

            return std::string(bytes.begin(), bytes.end());
        }
    };
}

#endif