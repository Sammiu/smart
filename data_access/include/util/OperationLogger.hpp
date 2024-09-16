#ifndef UTIL_OPERATION_LOGGER_HPP
#define UTIL_OPERATION_LOGGER_HPP

#include "dal/LoggerDal.hpp"

namespace common
{
    enum class LogType
    {
        FunctionOperation,
        System
    };

    enum class LogLevel
    {
        DEBUG,
        INFO,
        WARN,
        ERROR
    };

    class OperationLogger
    {

    private:
        static std::string getLogLevelString(LogLevel level);

    public:
        OperationLogger() {};
        ~OperationLogger() {};

        static void logFuntionDebug(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logFuntionInfo(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logFuntionWarn(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logFuntionError(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logSystemDebug(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logSystemInfo(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logSystemWarn(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
        static void logSystemError(const std::string &action, const std::string &target, const std::string &result, const std::string &reason = "");
    };
}

#endif