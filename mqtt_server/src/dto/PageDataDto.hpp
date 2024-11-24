#ifndef RPC_PAGE_DATA_DTO_HPP
#define RPC_PAGE_DATA_DTO_HPP

#include <string>
#include <nlohmann/json.hpp>

namespace rpcDto
{
    template <typename T>
    struct PageDataDto
    {
        PageDataDto(const bool &noMoreData, const int &nextLastId, const std::vector<T> &data)
            : noMoreData(noMoreData), data(data), nextLastId(nextLastId)
        {
        }

        bool noMoreData;
        std::vector<T> data;
        int nextLastId;
    };

    template <typename T>
    inline void to_json(nlohmann::json &j, const PageDataDto<T> &model)
    {
        j = nlohmann::json{
            {"noMoreData", model.noMoreData},
            {"nextLastId", model.nextLastId},
            {"data", model.data}};
    }
}

#endif