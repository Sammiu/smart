#include "dal/SceneTriggerDal.hpp"

namespace dataAccess
{
    const std::string SCENE_TRIGGER_TABLE_NAME = "scene_trigger";

    std::unordered_map<std::string, std::string> SceneTriggerDal::jsonToMap(const std::string &jsonString)
    {
        nlohmann::json jsonObject = nlohmann::json::parse(jsonString);
        std::unordered_map<std::string, std::string> resultMap;
        for (auto &item : jsonObject.items())
        {
            resultMap[item.key()] = item.value();
        }
        return resultMap;
    }

    int SceneTriggerDal::createTable()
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
                       "[event] VARCHAR(100),"
                       "[execMode] VARCHAR(50),"
                       "[flag] INTEGER DEFAULT 0,"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime('now','localtime')));");
            return _database_ptr->exec(sql);
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("create sceneTrigger", "database", "failure", e.what());
        }

        return SQLite::NOT_OK;
    }

    std::vector<SceneTriggerModel> SceneTriggerDal::getData(const uint32_t &sceneId)
    {
        std::vector<SceneTriggerModel> triggers;
        try
        {
            std::string sql = "select " + _tableName + ".*,device.name from " + _tableName;
            sql.append(" left join device on device.id =" + _tableName + ".thingId");
            sql.append(" where " + _tableName + ".sceneId=:sceneId");
            sql.append(" and " + _tableName + ".flag=:flag");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":sceneId", sceneId);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                SceneTriggerModel trigger;
                trigger.id = query.getColumn(0);
                trigger.sceneId = query.getColumn(1);
                trigger.thingId = query.getColumn(2);
                trigger.type = query.getColumn(3).getString();
                auto params = query.getColumn(4).getString();
                if (!params.empty())
                {
                    trigger.params = jsonToMap(params);
                }
                trigger.event = query.getColumn(5).getString();
                trigger.execMode = query.getColumn(6).getString();
                trigger.description = query.getColumn(8).getString();
                if (trigger.type == "smart_device_trigger")
                {
                    trigger.thingName = query.getColumn(10).getString();
                }

                triggers.push_back(std::move(trigger));
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get sceneTrigger", "sceneId " + sceneId, "failure", e.what());
        }
        return triggers;
    }

    std::vector<std::string> SceneTriggerDal::getTypes(const uint32_t &sceneId)
    {
        std::vector<std::string> types;
        try
        {
            std::string sql = "select type from " + _tableName;
            sql.append(" where sceneId=:sceneId and flag=:flag");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":sceneId", sceneId);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                types.emplace_back(query.getColumn(0).getString());
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("get trigger types", "sceneId " + sceneId, "failure", e.what());
        }
        return types;
    }

    std::vector<unsigned int> SceneTriggerDal::retrieveSceneForTrigger(const unsigned int &deviceId, const std::string &attrName)
    {
        std::vector<unsigned int> scenes;
        try
        {
            std::string sql = "select params, sceneId from " + _tableName;
            sql.append(" where thingId=:deviceId and type=:type and flag=:flag");
            SQLite::Statement query(getHandle(), sql);
            query.bind(":deviceId", deviceId);
            query.bind(":type", smart::global::SMART_DEVICE_TRIGGER);
            query.bind(":flag", 0);
            while (query.executeStep())
            {
                auto paramsStr = query.getColumn(0).getString();
                if (!paramsStr.empty())
                {
                    auto params = jsonToMap(paramsStr);
                    if (params["attrName"] == attrName)
                    {
                        scenes.emplace_back(query.getColumn(1));
                    }
                }
            }
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("retrieveSceneForTrigger", "deviceId " + deviceId, "failure", e.what());
        }

        return scenes;
    }

    bool SceneTriggerDal::batchInsetData(const std::vector<SceneTriggerModel> &triggers)
    {
        try
        {
            for (auto &item : triggers)
            {
                insertData(item);
            }
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("batch insert sceneTrigger", "", "failure", e.what());
            return false;
        }
    }

    bool SceneTriggerDal::insertData(const SceneTriggerModel &data)
    {
        try
        {
            std::string sql = "insert into " + _tableName;
            sql.append(" (sceneId,thingId,type,params,event,execMode,description)");
            sql.append("values(:sceneId,:thingId,:type,:params,:event,:execMode,:description)");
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
            query.bind(":event", data.event);
            query.bind(":execMode", data.execMode);
            query.bind(":description", data.description);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("insert sceneTrigger", "description " + data.description, "failure", e.what());
            return false;
        }
    }

    bool SceneTriggerDal::updateData(const SceneTriggerModel &data)
    {
        try
        {
            nlohmann::json paramsJson = data.params;

            std::string sql = "update " + _tableName;
            sql.append(" set sceneId=:sceneId,thingId=:thingId,type=:type,params=:params,");
            sql.append("event=:event,execMode=:execMode,description=:description");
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
            query.bind(":event", data.event);
            query.bind(":execMode", data.execMode);
            query.bind(":description", data.description);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            common::OperationLogger::logSystemError("update sceneTrigger", "id " + data.id, "failure", e.what());
            return false;
        }
    }

    bool SceneTriggerDal::deleteBySceneId(const uint32_t &sceneId)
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
            common::OperationLogger::logSystemError("delete sceneTrigger", "sceneId " + sceneId, "failure", e.what());
            return false;
        }
    }
}