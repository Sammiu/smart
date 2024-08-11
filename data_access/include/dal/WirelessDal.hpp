#ifndef WIRELESS_DAL_HPP
#define WIRELESS_DAL_HPP

#include "dal/BaseDal.hpp"
#include "model/WirelessModel.hpp"

namespace dataAccess
{
    class WirelessDal : public BaseDal<WirelessModel>
    {
    public:
        explicit WirelessDal(std::shared_ptr<SQLite::DataBase> &database)
            : BaseDal<WirelessModel>("wireless", database) {}
        ~WirelessDal(){};

        int createTable();
        void getData(std::vector<WirelessModel *> &wis_ptr);
        int insertData(const WirelessModel &data);
        int updateData(const WirelessModel &data);
        int deleteData(const int &id);
    };
}

#endif
