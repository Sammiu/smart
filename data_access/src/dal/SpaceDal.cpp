#include <string>
#include "model/SpaceModel.h"
#include "SpaceDal.h"

using namespace std;

namespace DataAccess
{
    int SpaceDal::createTable()
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS [" + _tableName;
        sql.append("]("
                   "[id] INTEGER NOT NULL PRIMARY KEY AUTOINCREMENT,"
                   "[name] VARCHAR(80),"
                   "[parentId] INTEGER,"
                   "[description] VARCHAR(200),"
                   "[createDateTime] DATETIME DEFAULT (datetime()))");

        return _database.exec(sql);
    }

    vector<shared_ptr<SpaceModel>> SpaceDal::getData()
    {
        std::string sql = "select * from " + _tableName;
        SQLite::Statement query(_database, sql);

        vector<shared_ptr<SpaceModel>> spces;
        while (query.executeStep())
        {
            shared_ptr<SpaceModel> space_ptr = make_shared<SpaceModel>();
            space_ptr->id = query.getColumn(0);
            space_ptr->name = query.getColumn(1).getString();
            space_ptr->parentId = query.getColumn(2);
            space_ptr->description = query.getColumn(3).getString();
            space_ptr->createDateTime = query.getColumn(4).getString();

            spces.push_back(space_ptr);
        }

        return spces;
    }

    vector<SpaceModel> SpaceDal::getData2()
    {
        std::string sql = "select * from " + _tableName;
        SQLite::Statement query(_database, sql);

        vector<SpaceModel> spces;
        while (query.executeStep())
        {
            int id = query.getColumn(0);
            string name = query.getColumn(1).getString();
            int parentId = query.getColumn(2);
            string description = query.getColumn(3).getString();
            string createDateTime = query.getColumn(4).getString();

            spces.push_back(SpaceModel(id, name, parentId, description, createDateTime));
        }

        return spces;
    }

    int SpaceDal::insertData(SpaceModel &data)
    {
        std::string sql = "INSERT INTO " + _tableName + "(name, parentId, description)"
                                                        "VALUES(:name,:parentId,:description)";
        SQLite::Statement query(_database, sql);
        query.bind(":name", data.name);
        query.bind(":parentId", data.parentId);
        query.bind(":description", data.description);
        return query.exec();
    }

    int SpaceDal::updateData(SpaceModel &data)
    {
        std::string sql = "UPDATE " + _tableName + " set name=:name, parentId=:parentId, description=:description where id=:id";
        SQLite::Statement query(_database, sql);
        query.bind(":name", data.name);
        query.bind(":parentId", data.parentId);
        query.bind(":description", data.description);
        query.bind(":id", data.id);
        return query.exec();
    }

    int SpaceDal::deleteData(int &&id)
    {
        std::string sql = "delete from " + _tableName + " where id = :id";
        SQLite::Statement query(_database, sql);
        query.bind(":id", id);
        return query.exec();
    }
}