#include <string>
#include "model/SpaceModel.h"
#include "dal/SpaceDal.h"

using namespace std;

namespace DataAccess
{
    int SpaceDal::createTable()
    {
        try
        {
            string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
            sql.append("]("
                       "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                       "[parentId] INTEGER,"
                       "[level] INTEGER,"
                       "[name] VARCHAR(80),"
                       "[description] VARCHAR(200),"
                       "[createDateTime] DATETIME DEFAULT (datetime()))");

            _database_ptr->exec(sql);
            return OK;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return NOT_OK;
    }

    vector<SpaceModel> SpaceDal::getData()
    {
        vector<SpaceModel> spaces;
        string sql = "select * from " + _tableName;
        Statement query(getHandle(), sql);
        while (query.executeStep())
        {
            SpaceModel space;
            space.id = query.getColumn(0);
            space.parentId = query.getColumn(1);
            space.level = query.getColumn(2);
            space.name = query.getColumn(3).getString();
            space.description = query.getColumn(4).getString();
            space.createDateTime = query.getColumn(5).getString();
            spaces.push_back(std::move(space));
        }

        return spaces;
    }

    bool SpaceDal::getSpaceById(const int &id, SpaceModel &space)
    {
        try
        {
            string sql = "select * from " + _tableName + "where id=:id";
            Statement query(getHandle(), sql);
            query.bind(":id", id);
            while (query.executeStep())
            {
                space.id = query.getColumn(0);
                space.parentId = query.getColumn(1);
                space.level = query.getColumn(2);
                space.name = query.getColumn(3).getString();
                space.description = query.getColumn(4).getString();
                space.createDateTime = query.getColumn(5).getString();
                return true;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }

    bool SpaceDal::insertData(const SpaceModel &data)
    {
        try
        {
            string sql = "INSERT INTO " + _tableName + "(name,parentId,level,description) VALUES(:name,:parentId,:level,:description)";
            Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":parentId", data.parentId);
            query.bind(":lavel", data.level);
            query.bind(":description", data.description);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }

    bool SpaceDal::updateData(const SpaceModel &data)
    {
        try
        {
            string sql = "UPDATE " + _tableName + " set name=:name, parentId=:parentId, description=:description where id=:id";
            Statement query(getHandle(), sql);
            query.bind(":name", data.name);
            query.bind(":parentId", data.parentId);
            query.bind(":description", data.description);
            query.bind(":id", data.id);
            query.exec();
            return false;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }

    bool SpaceDal::deleteData(const int &id)
    {
        try
        {
            string sql = "delete from " + _tableName + " where id = :id";
            Statement query(getHandle(), sql);
            query.bind(":id", id);
            query.exec();
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
        return false;
    }
}