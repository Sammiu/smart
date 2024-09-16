#include "util/OperationLogger.hpp"

namespace common
{
    std::string OperationLogger::getLogLevelString(LogLevel level)
    {
        switch (level)
        {
        case LogLevel::DEBUG:
            return "DEBUG";
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARN:
            return "WARN";
        case LogLevel::ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
        }
    }

    void OperationLogger::logFuntionDebug(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::FunctionOperation);
        log.type = getLogLevelString(LogLevel::DEBUG);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logFuntionInfo(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::FunctionOperation);
        log.type = getLogLevelString(LogLevel::INFO);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logFuntionWarn(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::FunctionOperation);
        log.type = getLogLevelString(LogLevel::WARN);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logFuntionError(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::FunctionOperation);
        log.type = getLogLevelString(LogLevel::ERROR);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logSystemDebug(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::System);
        log.type = getLogLevelString(LogLevel::DEBUG);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logSystemInfo(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::System);
        log.type = getLogLevelString(LogLevel::INFO);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logSystemWarn(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::System);
        log.type = getLogLevelString(LogLevel::WARN);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }

    void OperationLogger::logSystemError(const std::string &action, const std::string &target, const std::string &result, const std::string &reason)
    {
        dataAccess::LoggerModel log;
        log.category = static_cast<int>(LogType::System);
        log.type = getLogLevelString(LogLevel::ERROR);
        log.action = action;
        log.target = target;
        log.result = result;
        log.reason = reason;
        dataAccess::LoggerDal().insertLog(log);
    }
}