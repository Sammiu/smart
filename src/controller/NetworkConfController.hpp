#pragma once

#ifndef NetworkConfController_hpp
#define NetworkConfController_hpp

#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"

#include "NetworkConfDto.hpp"

using namespace oatpp;
using namespace std;

#include OATPP_CODEGEN_BEGIN(ApiController)

class NetworkConfController : public oatpp::web::server::api::ApiController
{
private:
public:
    NetworkConfController(OATPP_COMPONENT(shared_ptr<ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper) {}

    virtual ~NetworkConfController() {};

    oatpp::List<oatpp::Object<NetworkConfDto>> getNetworkConfs()
    {
        auto networkConfs = oatpp::List<oatpp::Object<NetworkConfDto>>::createShared();
        auto interfaces = oatpp::UnorderedFields<oatpp::Object<NetworkConfDto>>::createShared();
        struct ifaddrs *ifAddrStruct = nullptr;
        struct ifaddrs *ifa = nullptr;

        getifaddrs(&ifAddrStruct);

        for (ifa = ifAddrStruct; ifa != nullptr; ifa = ifa->ifa_next)
        {
            if (!ifa->ifa_addr)
                continue;
            std::string key(ifa->ifa_name);
            if (interfaces->find(key) == interfaces->end())
            {
                auto networkConf = oatpp::Object<NetworkConfDto>::createShared();
                networkConf->addresses = oatpp::Vector<oatpp::Object<NetworkAddressDto>>::createShared();
                networkConf->defGateways = getDefaultGateways();
                networkConf->networkCard = key;
                interfaces[key] = networkConf;
            }

            int family = ifa->ifa_addr->sa_family;
            if (family == AF_INET) // check it is IP4
            {
                auto addr = oatpp::Object<NetworkAddressDto>::createShared();
                char host[INET_ADDRSTRLEN];
                struct sockaddr_in *addr_in = (struct sockaddr_in *)ifa->ifa_addr;
                inet_ntop(AF_INET, &addr_in->sin_addr, host, sizeof(host));
                addr->ipAddress = host;

                char buffer[INET_ADDRSTRLEN];
                struct sockaddr_in *netmask = (struct sockaddr_in *)ifa->ifa_netmask;
                inet_ntop(family, &netmask->sin_addr, buffer, INET_ADDRSTRLEN);
                addr->subnetMask = buffer;

                interfaces[key]->addresses->push_back(addr);
            }
        }

        if (ifAddrStruct != nullptr)
            freeifaddrs(ifAddrStruct);

        for (auto it = interfaces->begin(); it != interfaces->end(); ++it)
        {
            networkConfs->push_back(it->second);
        }

        return networkConfs;
    }

    oatpp::Vector<String> getDefaultGateways()
    {
        auto defGateways = oatpp::Vector<String>::createShared();
        std::ifstream routeFile("/proc/net/route");
        std::string line;
        std::string gateway;

        while (std::getline(routeFile, line))
        {
            std::istringstream iss(line);
            std::string iface, destination, gatewayHex;

            iss >> iface >> destination >> gatewayHex;
            if (destination == "00000000")
            {
                in_addr_t gatewayAddr = static_cast<in_addr_t>(std::stoul(gatewayHex, nullptr, 16));
                struct in_addr gatewayInAddr = {gatewayAddr};
                gateway = inet_ntoa(gatewayInAddr);
                defGateways->push_back(gateway);
            }
        }

        return defGateways;
    }

    std::set<std::string> getDefGatewatSet()
    {
        std::set<std::string> defSet;
        std::ifstream routeFile("/proc/net/route");
        std::string line;

        while (std::getline(routeFile, line))
        {
            std::istringstream iss(line);
            std::string iface, destination, gatewayHex;

            iss >> iface >> destination >> gatewayHex;
            if (destination == "00000000")
            {
                in_addr_t gatewayAddr = static_cast<in_addr_t>(std::stoul(gatewayHex, nullptr, 16));
                struct in_addr gatewayInAddr = {gatewayAddr};
                std::string addr = inet_ntoa(gatewayInAddr);
                defSet.insert(addr);
            }
        }
        return defSet;
    }

    std::unordered_map<std::string, std::string> getNetwordAddressesByNetworkCard(std::string networkCard)
    {
        std::unordered_map<std::string, std::string> addressMap;
        struct ifaddrs *ifAddrStruct = nullptr;
        struct ifaddrs *ifa = nullptr;

        getifaddrs(&ifAddrStruct);

        for (ifa = ifAddrStruct; ifa != nullptr; ifa = ifa->ifa_next)
        {
            if (!ifa->ifa_addr)
                continue;
            std::string currCard(ifa->ifa_name);

            int family = ifa->ifa_addr->sa_family;
            if (currCard == networkCard && family == AF_INET) // check it is IP4
            {
                char host[INET_ADDRSTRLEN];
                struct sockaddr_in *addr_in = (struct sockaddr_in *)ifa->ifa_addr;
                inet_ntop(AF_INET, &addr_in->sin_addr, host, sizeof(host));

                char buffer[INET_ADDRSTRLEN];
                struct sockaddr_in *netmask = (struct sockaddr_in *)ifa->ifa_netmask;
                inet_ntop(family, &netmask->sin_addr, buffer, INET_ADDRSTRLEN);

                addressMap[host] = buffer;
            }
        }

        if (ifAddrStruct != nullptr)
            freeifaddrs(ifAddrStruct);

        return addressMap;
    }

    void executeCommand(const std::string &cmd)
    {
        std::string fullCmd = cmd;

        fullCmd = "echo 1 | sudo -S " + cmd.substr(5); // Remove the initial "sudo " from the command

        // Execute the command
        FILE *pipe = popen(fullCmd.c_str(), "r");
        if (!pipe)
        {
            std::cerr << "popen() failed!" << std::endl;
            return;
        }

        char buffer[128];
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
        {
            std::cout << buffer;
        }

        int returnCode = pclose(pipe);
        if (returnCode != 0)
        {
            std::cerr << "Command failed with return code: " << returnCode << std::endl;
        }
    }

    void setIPAddress(const std::string &interface, const std::string &ipAddress, const std::string &subnetMask)
    {
        std::string cmd = "sudo ip addr add " + ipAddress + "/" + subnetMask + " dev " + interface;
        executeCommand(cmd);
    }

    void removeIPAddress(const std::string &interface, const std::string &ipAddress)
    {
        std::string cmd = "sudo ip addr del " + ipAddress + "/24 dev " + interface;
        executeCommand(cmd);
    }

    void setDefaultGateway(const std::string &gateway)
    {
        std::string cmd = "sudo ip route add default via " + gateway;
        executeCommand(cmd);
    }

    void removeDefaultGateway(const std::string &gateway)
    {
        std::string cmd = "sudo ip route del default via " + gateway;
        executeCommand(cmd);
    }

public:
    ENDPOINT("GET", "/api/network/configs", getNetworkConf)
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::List<oatpp::Object<NetworkConfDto>>>>::createShared();
        resDto->data = getNetworkConfs();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/network/conf", updateNetworkConf, BODY_DTO(oatpp::Object<NetworkConfDto>, networkConfDto))
    {

        auto resDto = oatpp::Object<ResponseDto<Boolean>>::createShared();
        auto addressMap = getNetwordAddressesByNetworkCard(networkConfDto->networkCard);

        for (auto it = networkConfDto->addresses->begin(); it != networkConfDto->addresses->end(); ++it)
        {
            auto addr = *it;
            auto ipAddress = addr->ipAddress;
            auto networkCard = networkConfDto->networkCard;
            if (addressMap.count(ipAddress) > 0)
            {
                std::string newSubnetMask = addr->subnetMask;
                std::string oldSubnetMask = addressMap[ipAddress];
                addressMap.erase(addr->ipAddress);
                // ip地址 和 子网掩码一样，不执行任何操作 还有bug待修复
                if (newSubnetMask == oldSubnetMask)
                {
                    continue;
                }
                removeIPAddress(networkCard, ipAddress);
            }
            setIPAddress(networkCard, ipAddress, addr->subnetMask);
        }

        for (auto &oldAddr : addressMap)
        {
            removeIPAddress(networkConfDto->networkCard, oldAddr.first);
        }

        auto defGatewatSet = getDefGatewatSet();
        for (auto it = networkConfDto->defGateways->begin(); it != networkConfDto->defGateways->end(); ++it)
        {
            auto defGateway = *it;
            if (defGatewatSet.count(defGateway) > 0)
            {
                defGatewatSet.erase(defGateway);
            }
            else
            {
                setDefaultGateway(defGateway);
            }
        }

        for (auto &oldItem : defGatewatSet)
        {
            removeDefaultGateway(oldItem);
        }

        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif