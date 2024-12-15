#ifndef UDP_SERVER_HPP
#define UDP_SERVER_HPP

#include "Constants.hpp"

#include <fstream>
#include <iostream>
#include <cstring>
#include <string>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <nlohmann/json.hpp>

namespace core
{
    extern const int UDP_CLIENT_PORT;
    extern const int UDP_SERVER_PORT;
    extern const std::string SMART_HOME_PAIRING_EVENT;

    struct PairDevice
    {
        PairDevice()
        {
        }

        PairDevice(int version, const std::string &deviceId, const std::string &category)
            : version(version), deviceId(deviceId), category(category)
        {
        }

        int version;
        std::string deviceId;
        std::string category;
    };

    inline void to_json(nlohmann::json &j, const PairDevice &model)
    {
        j = nlohmann::json{
            {"version", model.version},
            {"deviceId", model.deviceId},
            {"category", model.category}};
    }

    template <typename T>
    struct SmartHomeEvent
    {
        int version;
        int messageId;
        long timestamp;
        std::string type;
        T dataPayload;

        static SmartHomeEvent fromJson(const nlohmann::json &j)
        {
            SmartHomeEvent event;
            event.version = j["version"];
            event.messageId = j["messageId"];
            event.timestamp = j["timestamp"];
            event.type = j["type"];
            if (j.contains("dataPayload"))
            {
                event.dataPayload = j["dataPayload"];
            }

            return event;
        }
    };

    template <typename T>
    inline void to_json(nlohmann::json &j, const SmartHomeEvent<T> &model)
    {
        j = nlohmann::json{
            {"version", model.version},
            {"messageId", model.messageId},
            {"timestamp", model.timestamp},
            {"type", model.type},
            {"dataPayload", model.dataPayload}};
    }

    class UdpServer
    {
    private:
        bool _listenerFlag;
        std::string _deviceId;
        std::thread _listenerThread;

        void listenting();
        std::string getSystemUuid();

    public:
        UdpServer() : _listenerFlag(false)
        {
            _deviceId = getSystemUuid();
        };
        ~UdpServer() { stopListener(); };
        void startListener();
        void stopListener();
    };
}

#endif