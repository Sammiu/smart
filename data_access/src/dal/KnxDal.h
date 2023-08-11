#pragma once

#include "BaseDal.h"
#include "model/KnxModel.h"
#include "lib_sqlite/SQLiteCpp.h"

namespace DataAccess
{
    class KnxDal : public BaseDal<KnxModel>
    {
    private:
        inline KnxModel *dataToObject(SQLite::Statement &query);

    public:
        explicit KnxDal(SQLite::DataBase &database)
            : BaseDal<KnxModel>("knx", database) {}

        int createTable();
        vector<KnxModel *> getData(int &deviceId);
        int insertData(KnxModel &data);
        int updateData(KnxModel &data);
        int deleteByDevice(int &deviceId);
        int deleteById(int &id);
    };
}