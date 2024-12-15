#include "UdpServer.hpp"

namespace core
{
    const int UDP_CLIENT_PORT = 13022;
    const int UDP_SERVER_PORT = 13033;
    const std::string SMART_HOME_PAIRING_EVENT = "pair_devices";

    void UdpServer::startListener()
    {
        _listenerFlag = true;
        _listenerThread = std::thread(&UdpServer::listenting, this);
    }

    void UdpServer::listenting()
    {
        struct sockaddr_in serverAddr;
        struct sockaddr_in clientAddr;
        socklen_t addrLen = sizeof(clientAddr);
        char buffer[1024];
        try
        {
            int socketFd = socket(AF_INET, SOCK_DGRAM, 0);
            if (socketFd < 0)
            {
                perror("socket creation failed");
                _listenerFlag = false;
            }

            memset(&serverAddr, 0, sizeof(serverAddr));
            serverAddr.sin_family = AF_INET;
            serverAddr.sin_addr.s_addr = INADDR_ANY;
            serverAddr.sin_port = htons(UDP_SERVER_PORT);

            if (bind(socketFd, (const struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
            {
                perror("bind failed");
                _listenerFlag = false;
            }

            while (_listenerFlag)
            {
                int n = recvfrom(socketFd, (char *)buffer, sizeof(buffer), MSG_WAITALL,
                                 (struct sockaddr *)&clientAddr, &addrLen);
                if (n < 0)
                {
                    perror("Recvfrom failed");
                    continue;
                }
                buffer[n] = '\0';

                // std::cout << "Message received: " << buffer << std::endl;

                nlohmann::json jsonObj = nlohmann::json::parse(buffer);
                SmartHomeEvent<std::string> receivedEvent = SmartHomeEvent<std::string>::fromJson(jsonObj);
                if (receivedEvent.type == SMART_HOME_PAIRING_EVENT)
                {
                    SmartHomeEvent<PairDevice> responseEvent;
                    responseEvent.type = SMART_HOME_PAIRING_EVENT;
                    responseEvent.dataPayload = PairDevice(1, _deviceId, smart::global::SMART_GATWAY);
                    responseEvent.version = receivedEvent.version;
                    responseEvent.timestamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

                    nlohmann::json responseJson = responseEvent;
                    std::string response = responseJson.dump();

                    std::cout << "Message send: " << response << std::endl;
             
                    clientAddr.sin_port = htons(UDP_CLIENT_PORT);
                    const char * str = response.c_str();
                    sendto(socketFd, str, strlen(str), 0, (const struct sockaddr *)&clientAddr, addrLen);
                }
            }

            close(socketFd);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(10));
            startListener(); // 自启动调用
        }
    }

    std::string UdpServer::getSystemUuid()
    {
        // 执行命令获取 BIOS 信息
        const char *cmd = "sudo dmidecode -t system | grep UUID";
        std::string result;

        // 使用 popen 执行命令并读取输出
        FILE *fp = popen(cmd, "r");
        if (fp == nullptr)
        {
            std::cerr << "Failed to run command" << std::endl;
            return "";
        }

        // 读取命令输出
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), fp) != nullptr)
        {
            result += buffer;
        }

        // 关闭文件指针
        pclose(fp);

        // 查找 UUID 并去除多余的空白字符
        size_t pos = result.find("UUID:");
        if (pos != std::string::npos)
        {
            result = result.substr(pos + 5); // 移除 "UUID:" 前缀
            // 移除可能的换行符或额外空格
            result.erase(result.find_last_not_of(" \n\r\t") + 1);
            return result;
        }

        return "";
    }

    void UdpServer::stopListener()
    {
        if (_listenerFlag)
        {
            _listenerFlag = false;
            if (_listenerThread.joinable())
            {
                _listenerThread.join();
            }
        }
    }
}