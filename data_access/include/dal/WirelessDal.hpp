#pragma once

#include "dal/BaseDal.hpp"
#include "model/WirelessModel.hpp"

namespace dataAccess
{
    class WirelessDal : public BaseDal<WirelessModel>
    {
    public:
        explicit WirelessDal(shared_ptr<DataBase> &database)
            : BaseDal<WirelessModel>("wireless", database) {}
        virtual ~WirelessDal(){};

        int createTable();
        void getData(vector<WirelessModel *> &wis_ptr);
        int insertData(const WirelessModel &data);
        int updateData(const WirelessModel &data);
        int deleteData(const int &id);
    };
}
