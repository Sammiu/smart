#ifndef DEVICE_MODEL_HPP
#define DEVICE_MODEL_HPP

namespace dataAccess
{
    struct DeviceModel
    {
    public:
        DeviceModel() : id(0), productId(0), spaceId(0), protocol(0)
        {
        }

        std::uint32_t id;
        std::uint32_t productId;
        uint32_t spaceId;
        std::string remoteId;
        std::string categoryKey;
        std::string name;
        std::string mac;
        std::string enName;
        std::string productName;
        std::string spaceName;
        std::uint32_t protocol;
        std::string serialNumber;
        std::string description;
        std::string createDateTime;
    };

    inline void to_json(nlohmann::json &j, const DeviceModel &model)
    {
        j = nlohmann::json{
            {"categoryKey", model.categoryKey},
            {"spaceId", model.spaceId},
            {"spaceName", model.spaceName},
            {"name", model.name},
            {"id", model.id}};
    }
}

#endif