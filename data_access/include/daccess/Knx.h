#pragma once

#include <vector>
#include "model/KnxModel.h"
#include "lib_sqlite/DataBase.h"
#include "../src/dal/KnxDal.h"

using namespace std;
namespace DataAccess
{
    using Knxs = vector<KnxModel *>;

    class Knx
    {
    private:
        KnxDal _dal;

    public:
        explicit Knx(SQLite::DataBase &database) : _dal(KnxDal(database)) {}

        struct Deleter
        {
            void operator()(Knxs *knxs_ptr);
        };

        int createTable();
        shared_ptr<Knxs> getData(int &deviceId);
        int insertData(KnxModel &data);
        int updateData(KnxModel &data);
        int deleteByDevice(int &deviceId);
        int deleteById(int &id);
    };
}