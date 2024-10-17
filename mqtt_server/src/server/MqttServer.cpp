#include "server/MqttServer.hpp"
#include "handler/SceneHandler.hpp"
#include "handler/SmartDevHandler.hpp"
#include "util/OperationLogger.hpp"

namespace rpc
{
    void MqttServer::registerHnadler()
    {
        _topicHandles.emplace_back(std::make_unique<SceneHandler>());
        _topicHandles.emplace_back(std::make_unique<SmartDevHandler>());

        for (auto &handler : _topicHandles)
        {
            auto handlerMessages = handler->getHandlerMessages();
            for (auto handlerMessage : handlerMessages)
            {
                _handlers[handlerMessage.first] = handlerMessage.second;
            }
        }
    }

    bool MqttServer::try_reconnect(mqtt::client &cli)
    {
        constexpr int N_ATTEMP = 30;
        for (size_t i = 0; i < N_ATTEMP && !cli.is_connected(); i++)
        {
            try
            {
                cli.connect();
                return true;
            }
            catch (const std::exception &e)
            {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
        }

        return false;
    }

    void MqttServer::processListen()
    {
        mqtt::create_options createOpts(MQTTVERSION_5);
        mqtt::client cli(SERVER_ADDRESS, CLIENT_ID, createOpts);

        auto connOpts = mqtt::connect_options_builder()
                            .keep_alive_interval(std::chrono::seconds(20))
                            .clean_start()
                            .finalize();

        connOpts.set_user_name("sammiu");
        connOpts.set_password("123456Peng");

        const std::vector<int> qoss{1, 1};
        const std::vector<std::string> topics{"request/math", "request/math/#"};

        try
        {
            cli.connect(connOpts);
            cli.subscribe(topics, qoss);

            while (!_stopFlag.load())
            {
                auto message = cli.consume_message();
                if (!message)
                {
                    if (!cli.is_connected())
                    {
                        if (try_reconnect(cli))
                        {
                            cli.subscribe(topics, qoss);
                        }
                    }
                }

                const mqtt::properties &props = message->get_properties();
                if (props.contains(RESPONSE_TOPIC) && props.contains(CORRELATION_DATA))
                {
                    mqtt::binary corrId = mqtt::get<std::string>(props, CORRELATION_DATA);
                    std::string reply_to = mqtt::get<std::string>(props, RESPONSE_TOPIC);

                    auto topic = message->get_topic();
                    if (_handlers.count(topic) == 0)
                    {
                        ActionResult<std::string> result(404, "Not found rpc service");
                        nlohmann::json jsonData = result;
                        auto reply_message = mqtt::message::create(reply_to, jsonData.dump(), 1, false);
                        cli.publish(reply_message);
                        continue;
                    }

                    auto handler = _handlers[topic];
                    if (handler)
                    {
                        std::string result = (*handler)(message->to_string());
                        auto reply_message = mqtt::message::create(reply_to, result, 1, false);
                        reply_message->set_properties(props);
                        cli.publish(reply_message);
                    }
                }
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << std::endl;
            common::OperationLogger::logSystemError("create device table", "database", "failure", e.what());
        }
    }

    void MqttServer::startup()
    {
        registerHnadler();
        _listenerThread = std::thread(std::bind(&MqttServer::processListen, this));
    }
}