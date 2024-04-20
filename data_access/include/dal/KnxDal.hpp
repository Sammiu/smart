#pragma once

#include "BaseDal.hpp"
#include "model/KnxModel.hpp"

namespace dataAccess
{
    class KnxDal : public BaseDal<KnxModel>
    {
    private:
        inline KnxModel *dataToObject(SQLite::Statement &query);

    public:
        explicit KnxDal(shared_ptr<DataBase> &database)
            : BaseDal<KnxModel>("knx", database) {}

        int createTable();
        void getData(int &deviceId, vector<KnxModel *> &knxs_ptr);
        int insertData(KnxModel &data);
        int updateData(KnxModel &data);
        int deleteByDevice(int &deviceId);
        int deleteById(int &id);
    };
}