#include "dal/SceneExecRecordDal.hpp"

namespace dataAccess
{
    const std::string SCENE_EXEC_RECORD_TABLE_NAME = "scene_exec_record";

    int SceneExecRecordDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[thingId] INTEGER,"
                       "[type] VARCHAR(50),"
                       "[attr] VARCHAR(50),"
                       "[success] INTEGER,"
                       "[dateTime] DATETIME DEFAULT(datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create scene exec record table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<SceneExecRecordModel> SceneExecRecordDal::getData()
    {
        std::vector<SceneExecRecordModel> records;
        try
        {
            std::string sql = "select * from " + _tableName;
            SQLite::Statement query(getHandle(), sql);
            while (query.executeStep())
            {
                SceneExecRecordModel record;
                record.id = query.getColumn(0);
                record.thingId = query.getColumn(1);
                record.type = query.getColumn(2).getString();
                record.attr = query.getColumn(3).getString();
                record.success = query.getColumn(4).getBool();
                record.dateTime = query.getColumn(5).getString();
                records.push_back(record);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene exec record", "all", "failure", e.what());
        }
        return records;
    }

    bool SceneExecRecordDal::insertData(const SceneExecRecordModel &data)
    {
        try
        {
            std::string sql = "INSERT INTO " + _tableName + "(thingId,type,attr,success) VALUES(:thingId,:type,:attr,:success)";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":thingId", data.thingId);
            query.bind(":type", data.type);
            query.bind(":attr", data.attr);
            query.bind(":success", data.success);
            query.execTheReturnRowId();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert exec record", "type " + data.type, "failure", e.what());
            return false;
        }
    }
}
