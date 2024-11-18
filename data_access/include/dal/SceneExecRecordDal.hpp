#ifndef SCENE_EXEC_RECORD_DAL_HPP
#define SCENE_EXEC_RECORD_DAL_HPP

#include "BaseDal.hpp"
#include "model/SceneExecRecordModel.hpp"
#include "util/OperationLogger.hpp"

namespace dataAccess
{
    extern const std::string SCENE_EXEC_RECORD_TABLE_NAME;

    class SceneExecRecordDal : public BaseDal<SceneExecRecordModel>
    {
    private:
        /* data */
    public:
        SceneExecRecordDal() : BaseDal<SceneExecRecordModel>(SCENE_EXEC_RECORD_TABLE_NAME) {}

        explicit SceneExecRecordDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<SceneExecRecordModel>(SCENE_EXEC_RECORD_TABLE_NAME, database) {}

        int createTable();
        std::vector<SceneExecRecordModel> getData(const int &pageSize, const int &lastId, const std::string &limitDate);
        int getTotalCount(const int &lastId, const std::string &limitDate);
        bool insertData(const SceneExecRecordModel &data);
    };
}

#endif