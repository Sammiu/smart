#ifndef MQTT_SERVER_HPP
#define MQTT_SERVER_HPP

#include <atomic>
#include <chrono>
#include <mqtt/client.h>
#include <string>
#include <thread>
#include "handler/TopicHandler.hpp"

namespace rpc
{
    const std::string CLIENT_ID{"rcp_math_server"};
    const std::string SERVER_ADDRESS{"mqtt://localhost:1883"};

    constexpr auto CORRELATION_DATA = mqtt::property::CORRELATION_DATA;
    constexpr auto RESPONSE_TOPIC = mqtt::property::RESPONSE_TOPIC;

    class MqttServer
    {
    private:
        std::atomic<bool> _stopFlag;
        std::thread _listenerThread;
        std::vector<std::unique_ptr<TopicHandler>> _topicHandles;
        std::unordered_map<std::string, std::shared_ptr<HandlerMessage>> _handlers;

        void registerHnadler();
        bool try_reconnect(mqtt::client &cli);
        void processListen();

    public:
        MqttServer() : _stopFlag(false) {}
        ~MqttServer() {}

        void startup();
    };
}

#endif
