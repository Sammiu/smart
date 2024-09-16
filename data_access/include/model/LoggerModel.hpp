#ifndef LOG_MODEL_HPP
#define LOG_MODEL_HPP

#include <string>

namespace dataAccess
{
    struct LoggerModel
    {
        unsigned int id;
        int category;
        std::string type;
        std::string userId;
        std::string action;
        std::string target;
        std::string result;
        std::string reason;
        std::string createDateTime;
    };

}

#endif