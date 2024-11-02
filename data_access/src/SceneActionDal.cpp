#include "dal/SceneActionDal.hpp"

namespace dataAccess
{
    const std::string SCENE_ACTION_TABLE_NAME = "scene_action";

    std::unordered_map<std::string, std::string> SceneActionDal::jsonToMap(const std::string &jsonString)
    {
        nlohmann::json jsonObject = nlohmann::json::parse(jsonString);
        std::unordered_map<std::string, std::string> resultMap;
        for (auto &item : jsonObject.items())
        {
            resultMap[item.key()] = item.value();
        }
        return resultMap;
    }

    int SceneActionDal::createTable()
    {
        try
        {
            std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[sceneId] INTEGER CONSTRAINT[foreign_key] REFERENCES[scene]([id]) ON DELETE CASCADE,"
                       "[thingId] INTEGER,"
                       "[type] VARCHAR(50),"
                       "[params] VARCHAR(1000),"
                       "[enable] INTEGER,"
                       "[execMode] VARCHAR(50),"
                       "[delay] INTEGER,"
                       "[flag] INTEGER DEFAULT 0,"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create sceneAction table", "database", "failure", e.what());
        }

        return SQLite::NOT_OK;
    }

    std::vector<SceneActionModel> SceneActionDal::getData(const uint32_t &sceneId)
    {
        std::vector<SceneActionModel> actions;
        try
        {
            std::string sql = "select " + _tableName + ".*,device.name as dName,scene.name as sName from " + _tableName;
            sql.append(" left join device on device.id =" + _tableName + ".thingId");
            sql.append(" left join scene on scene.id =" + _tableName + ".thingId");
            sql.append(" where " + _tableName + ".sceneId=:sceneId");
            sql.append(" and " + _tableName + ".flag=:flag");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":sceneId", sceneId);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                SceneActionModel action;
                action.id = query.getColumn(0);
                action.sceneId = query.getColumn(1);
                action.thingId = query.getColumn(2);
                action.type = query.getColumn(3).getString();
                action.params = jsonToMap(query.getColumn(4).getString());
                action.enable = query.getColumn(5).getBool();
                action.execMode = query.getColumn(6).getString();
                action.delay = query.getColumn(7);
                action.description = query.getColumn(9).getString();
                if (action.type == smart::global::SMART_DEVICE_ACTION)
                {
                    action.thingName = query.getColumn(11).getString();
                }
                else if (action.type == smart::global::SMART_SCENE_ACTION)
                {
                    action.thingName = query.getColumn(12).getString();
                }

                actions.push_back(action);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get sceneAction", "sceneId " + sceneId, "failure", e.what());
        }
        return actions;
    }

    bool SceneActionDal::batchInsetData(const std::vector<SceneActionModel> &actions)
    {
        try
        {
            for (auto &item : actions)
            {
                insertData(item);
            }
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("batch insert sceneAction", "size " + actions.size(), "failure", e.what());
            return false;
        }
    }

    bool SceneActionDal::insertData(const SceneActionModel &data)
    {
        std::string sql = "insert into " + _tableName;
        sql.append(" (sceneId,thingId,type,params,enable,execMode,delay,description)");
        sql.append("values(:sceneId,:thingId,:type,:params,:enable,:execMode,:delay,:description)");
        SQLite::Statement query(getHandle(), sql);
        query.bind(":sceneId", data.sceneId);
        query.bind(":thingId", data.thingId);
        query.bind(":type", data.type);
        if (data.params.empty())
        {
            query.bind(":params", nullptr);
        }
        else
        {
            nlohmann::json paramsJson = data.params;
            query.bind(":params", paramsJson.dump());
        }
        query.bind(":enable", data.enable);
        query.bind(":execMode", data.execMode);
        query.bind(":delay", data.delay);
        query.bind(":description", data.description);
        query.exec();
        return true;
    }

    bool SceneActionDal::updateData(const SceneActionModel &data)
    {
        try
        {
            std::string sql = "update " + _tableName;
            sql.append(" set sceneId=:sceneId,thingId=:thingId,type=:type,params=:params,");
            sql.append("enable=:enable,execMode=:execMode,delay=:delay,description=:description");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":sceneId", data.sceneId);
            query.bind(":thingId", data.thingId);
            query.bind(":type", data.type);
            if (data.params.empty())
            {
                query.bind(":params", nullptr);
            }
            else
            {
                nlohmann::json paramsJson = data.params;
                query.bind(":params", paramsJson.dump());
            }
            query.bind(":enable", data.enable);
            query.bind(":execMode", data.execMode);
            query.bind(":delay", data.delay);
            query.bind(":description", data.description);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update sceneAction", "id " + data.id, "failure", e.what());
            return false;
        }
    }

    bool SceneActionDal::deleteBySceneId(const uint32_t &sceneId)
    {
        try
        {
            std::string sql = "update " + _tableName + " set flag=1 where sceneId=:sceneId";
            SQLite::Statement query(getHandle(), sql);
            query.bind(":sceneId", sceneId);
            return query.exec();
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("delete sceneAction", "sceneId " + sceneId, "failure", e.what());
            return false;
        }
    }

    std::vector<SceneTaskAction> SceneActionDal::getTaskActions(const uint32_t &sceneId)
    {
        std::vector<SceneTaskAction> actions;
        try
        {
            std::string sql = "select " + _tableName + ".*,device.mac as macAddress from " + _tableName;
            sql.append(" left join device on device.id =" + _tableName + ".thingId");
            sql.append(" where " + _tableName + ".sceneId=:sceneId");
            sql.append(" and " + _tableName + ".flag=:flag");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":sceneId", sceneId);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                SceneTaskAction action;
                action.thingId = query.getColumn(2);
                action.execType = query.getColumn(3).getString();
                action.enable = query.getColumn(5).getBool();
                action.delay = query.getColumn(7);
                action.description = query.getColumn(9).getString();
                action.macAddress = query.getColumn(11).getString();

                auto jsonStr = query.getColumn(4).getString();
                nlohmann::json jsonObject = nlohmann::json::parse(jsonStr);
                if (action.execType == smart::global::SMART_DEVICE_ACTION)
                {
                    action.ctlAttr = jsonObject["ctlAttr"];
                }
                else if (action.execType == smart::global::SMART_SCENE_ACTION)
                {
                    action.sceneType = jsonObject["type"];
                }
                actions.push_back(action);
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get sceneTaskAction", "sceneId " + sceneId, "failure", e.what());
        }

        return actions;
    }
}