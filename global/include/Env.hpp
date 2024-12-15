#ifndef GLOBAL_ENV_HPP
#define GLOBAL_ENV_HPP

#include <fstream>
#include <unistd.h>
#include <limits.h>
#include <stdexcept>
#include <string>
#include <nlohmann/json.hpp>

namespace smart
{
    namespace global
    {
        class Env
        {

        public:
            Env() {}
            ~Env() {}

            static std::string getExecutablePath()
            {
                char result[PATH_MAX];
                ssize_t count = readlink("/proc/self/exe", result, PATH_MAX);
                if (count != -1)
                {
                    return std::string(result, count);
                }
                throw std::runtime_error("failed to get executable path");
            }

            static std::string getInstallPath()
            {
                std::string execPath = getExecutablePath();
                if (!execPath.empty())
                {
                    // 找到最后一个斜杠
                    size_t pos = execPath.find_last_of('/');
                    if (pos != std::string::npos)
                    {
                        return execPath.substr(0, pos + 1);
                    }
                }
                return "";
            }

            static nlohmann::json getConfig()
            {
                auto path = getInstallPath() + "config.json";
                std::ifstream configFile(path);
                if (!configFile.is_open())
                {
                    throw std::runtime_error("Failed to open config file.");
                }
                nlohmann::json config;
                configFile >> config;
                configFile.close();
                return config;
            }
        };
    }
}
#endif