#ifndef OperationLogger_HPP
#define OperationLogger_HPP

#include "BaseDal.hpp"
#include "model/LoggerModel.hpp"

namespace dataAccess
{
    extern const std::string LOG_TABLE_NAME;

    class LoggerModel;

    class LoggerDal : public BaseDal<LoggerModel>
    {
    private:
        /* data */
    public:
        LoggerDal() : BaseDal<LoggerModel>(LOG_TABLE_NAME) {}

        explicit LoggerDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<LoggerModel>(LOG_TABLE_NAME, database) {}

        int createTable();
        std::vector<LoggerModel> getLogs(const unsigned int &offset,
                                         const unsigned int &limit,
                                         const unsigned int &category,
                                         const std::string &type);

        unsigned int getTotal(const unsigned int &category, const std::string &type);
        void insertLog(const LoggerModel &log);
        std::string join(const std::vector<std::string> &conditions, const std::string &delimiter);
    };
}

#endif