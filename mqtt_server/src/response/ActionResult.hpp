#ifndef ACTION_RESULT_HPP
#define ACTION_RESULT_HPP

#include <nlohmann/json.hpp>
#include <string>

namespace rpc
{
    template <typename T>
    struct ActionResult
    {
        template <typename U = T, typename std::enable_if<!std::is_same<U, std::string>::value>::type * = nullptr>
        explicit ActionResult(const T &data) : code(200), data(data), success(true) {}
        explicit ActionResult(const std::string &message) : code(200), message(message), success(false) {}
        ActionResult(int code, const std::string &message) : code(code), message(message), success(false) {}

        int code;
        T data;
        std::string message;
        bool success;
    };

    // 为 ActionResult 定义 to_json 函数
    template <typename T>
    void to_json(nlohmann::json &j, const ActionResult<T> &result)
    {
        j = nlohmann::json{
            {"code", result.code},
            {"data", result.data}, // data 通过 T 的 to_json 自动处理
            {"message", result.message},
            {"success", result.success}};
    }
}

#endif