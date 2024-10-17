#include "dal/SceneDal.hpp"
#include "dal/SceneActionDal.hpp"
#include "dal/SceneTriggerDal.hpp"

namespace dataAccess
{
    const std::string SCENE_TABLE_NAME = "scene";

    int SceneDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[spaceId] INTEGER,"
                       "[name] VARCHAR(50),"
                       "[icon] VARCHAR(50),"
                       "[enable] INTEGER,"
                       "[sort] INTEGER,"
                       "[flag] INTEGER DEFAULT 0,"
                       "[description] VARCHAR(100),"
                       "[lastExecutionTime]	DATETIME,",
                       "[createTime] DATETIME DEFAULT(datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create scene table", "database", "failure", e.what());
            return SQLite::NOT_OK;
        }
    }

    std::vector<SceneModel> SceneDal::getData()
    {
        std::vector<SceneModel> scenes;
        try
        {
            std::string sql = "select * from " + _tableName + " where flag=:flag";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                SceneModel scene;
                scene.id = query.getColumn(0);
                scene.spaceId = query.getColumn(1);
                scene.name = query.getColumn(2).getString();
                scene.icon = query.getColumn(3).getString();
                scene.enable = query.getColumn(4).getBool();
                scene.sort = query.getColumn(5);
                scene.lastExecutionTime = query.getColumn(8).getString();
                scene.createDateTime = query.getColumn(9).getString();
                scenes.push_back(scene);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene", "all", "failure", e.what());
        }
        return scenes;
    }

    std::vector<SceneModel> SceneDal::getDataWithNotInclude(const int &sceneId)
    {
        std::vector<SceneModel> scenes;
        try
        {
            std::string sql = "select * from " + _tableName + " where id !=:id and flag=:flag";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", sceneId);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                SceneModel scene;
                scene.id = query.getColumn(0);
                scene.spaceId = query.getColumn(1);
                scene.name = query.getColumn(2).getString();
                scene.icon = query.getColumn(3).getString();
                scene.enable = query.getColumn(4).getBool();
                scene.sort = query.getColumn(5);
                scene.createDateTime = query.getColumn(9).getString();
                scenes.push_back(scene);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene", "sceneId not include " + sceneId, "failure", e.what());
        }
        return scenes;
    }

    bool SceneDal::getDataById(const int &sceneId, SceneModel &scene)
    {
        try
        {
            std::string sql = "select * from " + _tableName + " where id=:id and flag=:flag";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", sceneId);
            query.bind(":flag", 0);
            if (query.executeStep())
            {
                scene.id = query.getColumn(0);
                scene.spaceId = query.getColumn(1);
                scene.name = query.getColumn(2).getString();
                scene.icon = query.getColumn(3).getString();
                scene.enable = query.getColumn(4).getBool();
                scene.description = query.getColumn(7).getString();
                return true;
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene", "sceneId " + sceneId, "failure", e.what());
        }
        return false;
    }

    bool SceneDal::getStatus(const int &sceneId)
    {
        try
        {
            std::string sql = "select enable from " + _tableName + " where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", sceneId);
            if (query.executeStep())
            {
                return query.getColumn(0).getBool();
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get scene status", "sceneId " + sceneId, "failure", e.what());
        }
        return false;
    }

    bool SceneDal::updateStatus(const int &sceneId, bool enable)
    {
        try
        {
            std::string sql = "update " + _tableName + " set enable=:enable where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":enable", enable);
            query.bind(":id", sceneId);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update scene status", "sceneId " + sceneId, "failure", e.what());
            return false;
        }
    }

    bool SceneDal::insertData(const SceneModel &data)
    {
        SQLite::Transaction trans(getDatabase());
        try
        {
            std::string sql = "insert into " + _tableName;
            sql.append("(spaceId,name,icon,enable,sort,description)");
            sql.append("values(:spaceId,:name,:icon,:enable,(SELECT count(id) FROM scene),:description)");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":spaceId", data.spaceId);
            query.bind(":name", data.name);
            query.bind(":icon", data.icon);
            query.bind(":enable", data.enable);
            query.bind(":description", data.description);
            int sceneId = query.execTheReturnRowId();

            SceneActionDal actionDal(_database_ptr);
            for (auto action : data.actions)
            {
                action.sceneId = sceneId;
                actionDal.insertData(action);
            }

            SceneTriggerDal triggerDal(_database_ptr);

            for (auto trigger : data.triggers)
            {
                trigger.sceneId = sceneId;
                triggerDal.insertData(trigger);
            }

            trans.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert scene", "name " + data.name, "failure", e.what());
            trans.rollback();
        }
        return false;
    }

    bool SceneDal::updateData(const SceneModel &data)
    {
        SQLite::Transaction trans(getDatabase());
        try
        {
            std::string sql = "update " + _tableName;
            sql.append(" set spaceId=:spaceId, name=:name, icon=:icon, description=:description where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", data.id);
            query.bind(":spaceId", data.spaceId);
            query.bind(":name", data.name);
            query.bind(":icon", data.icon);
            query.bind(":description", data.description);
            query.exec();

            SceneActionDal actionDal(_database_ptr);
            actionDal.deleteBySceneId(data.id);
            for (auto action : data.actions)
            {
                action.sceneId = data.id;
                actionDal.insertData(action);
            }

            SceneTriggerDal triggerDal(_database_ptr);
            triggerDal.deleteBySceneId(data.id);
            for (auto trigger : data.triggers)
            {
                trigger.sceneId = data.id;
                triggerDal.insertData(trigger);
            }

            trans.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update scene", "sceneId " + data.id, "failure", e.what());
            trans.rollback();
        }
        return false;
    }

    bool SceneDal::deleteData(const uint32_t &id)
    {
        SQLite::Transaction trans(getDatabase());
        try
        {
            std::string sql = "update " + _tableName + " set flag=1 where id=:id";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();

            SceneActionDal actionDal(_database_ptr);
            actionDal.deleteBySceneId(id);
            SceneTriggerDal triggerDal(_database_ptr);
            triggerDal.deleteBySceneId(id);

            trans.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete scene", "sceneId " + id, "failure", e.what());
            trans.rollback();
        }
        return false;
    }

    bool SceneDal::updateLastExecTime(const uint32_t &sceneId)
    {
        try
        {
            std::string sql = "update " + _tableName;
            sql.append(" set lastExecutionTime=(datetime('now','localtime')) where id=:id");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":id", sceneId);
            query.exec();

            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update scene lastExecutionTime", "sceneId " + sceneId, "failure", e.what());
            return false;
        }
    }
}