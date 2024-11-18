#ifndef RPC_PAGE_DATA_DTO_HPP
#define RPC_PAGE_DATA_DTO_HPP

#include <string>
#include <set>
#include <nlohmann/json.hpp>

namespace rpcDto
{
    template <typename T>
    struct PageDataDto
    {
        PageDataDto(const bool &hasMore, const int &nextLastId, const std::vector<T> &data)
            : hasMore(hasMore), data(data), nextLastId(nextLastId)
        {
        }

        bool hasMore;
        std::vector<T> data;
        int nextLastId;
    };

    template <typename T>
    inline void to_json(nlohmann::json &j, const PageDataDto<T> &model)
    {
        j = nlohmann::json{
            {"hasMore", model.hasMore},
            {"nextLastId", model.nextLastId},
            {"data", model.data}};
    }
}

#endif