#ifndef PANEL_BTN_RECORD_DAL_HPP
#define PANEL_BTN_RECORD_DAL_HPP

#include "BaseDal.hpp"
#include "model/PanelKeyLogModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string PANEL_KEY_LOG_TABLE_NAME;

    class PanelKeyLogDal : public BaseDal<PanelKeyLogModel>
    {
    private:
        /* data */
    public:
        PanelKeyLogDal() : BaseDal<PanelKeyLogModel>(PANEL_KEY_LOG_TABLE_NAME) {};

        explicit PanelKeyLogDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<PanelKeyLogModel>(PANEL_KEY_LOG_TABLE_NAME, database) {}

        int createTable();
        std::vector<PanelKeyLogModel> getLatestData(const int &deviceId);
        std::vector<PanelKeyLogModel> getData(const int &deviceId, const int &pageSize, const int &lastId, const std::string &limitDate);
        int getTotalCount(const int &deviceId, const int &lastId, const std::string &limitDate);
        bool insertData(const PanelKeyLogModel &data);
    };
}

#endif