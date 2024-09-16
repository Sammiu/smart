#pragma once

#ifndef LOGGER_SERVICE_HPP
#define LOGGER_SERVICE_HPP

#include "dal/LoggerDal.hpp"
#include "ResponseDto.hpp"
#include "LoggerPageDto.hpp"

class LoggerService
{
public:
    LoggerService() {};
    virtual ~LoggerService() {};

    oatpp::Object<ResponseDto<oatpp::Object<LoggerPageDto>>> getLogs(const unsigned int &offset,
                                                                                    const unsigned int &limit,
                                                                                    const unsigned int &category,
                                                                                    const std::string &type)
    {
        dataAccess::LoggerDal dal;
        auto resDto = ResponseDto<oatpp::Object<LoggerPageDto>>::createShared();
        auto pageDto = oatpp::Object<LoggerPageDto>::createShared();

        auto data = oatpp::Vector<oatpp::Object<LoggerDto>>::createShared();
        auto logs = dal.getLogs(offset, limit, category, type);
        for (const auto &log : logs)
        {
            auto dto = oatpp::Object<LoggerDto>::createShared();
            dto->id = log.id;
            dto->category = log.category;
            dto->type = log.type;
            dto->userId = log.userId;
            dto->action = log.action;
            dto->target = log.target;
            dto->result = log.result;
            dto->reason = log.reason;
            dto->createDateTime = log.createDateTime;
            data->push_back(dto);
        }
        pageDto->logs = data;
        pageDto->total = dal.getTotal(category, type);
        resDto->data = pageDto;

        return resDto;
    }
};

#endif