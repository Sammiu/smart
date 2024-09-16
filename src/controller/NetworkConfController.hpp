#ifndef NetworkConfController_hpp
#define NetworkConfController_hpp

#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#include "BaseController.hpp"
#include "NetworkConfDto.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class NetworkConfController : public BaseController
{
private:
public:
    NetworkConfController() {}

    ~NetworkConfController() {};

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
                auto desc = getInterfaceDescription(key);

                if (desc.empty())
                {
                    continue;
                }

                auto networkConf = oatpp::Object<NetworkConfDto>::createShared();
                networkConf->addresses = oatpp::Vector<oatpp::Object<NetworkAddressDto>>::createShared();
                networkConf->defGateways = getDefaultGateways();
                networkConf->networkCard = key;
                networkConf->dhcp = isDHCPEnabled(key);
                networkConf->description = desc;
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

    std::string getInterfaceDescription(const std::string &interfaceName)
    {
        std::string path = "/sys/class/net/" + interfaceName + "/device/uevent";
        std::ifstream file(path);
        std::string line;
        std::string description;

        if (!file.is_open())
        {
            return "";
        }

        while (std::getline(file, line))
        {
            if (line.find("DRIVER=") == 0)
            {
                description = line.substr(7); // 取出 DRIVER= 后面的部分
                break;
            }
        }

        return description;
    }

    bool isDHCPEnabled(const std::string &interfaceName)
    {
        std::string command = "ip a show " + interfaceName + " | grep -q 'inet.*dynamic'";
        return system(command.c_str()) == 0;
    }

    void executeCommand(const std::string &cmd)
    {
        std::string fullCmd = cmd;

        fullCmd = "echo 1 | sudo -S " + cmd.substr(5); // Remove the initial "sudo " from the command

        // Execute the command
        FILE *pipe = popen(fullCmd.c_str(), "r");
        if (!pipe)
        {
            common::OperationLogger::logFuntionError("executeCommand", cmd, "failure", "popen() failed!");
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
            common::OperationLogger::logFuntionError("executeCommand", cmd, "failure", "Command failed with return code: " + returnCode);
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

    // 启用 DHCP
    bool enableDHCP(const std::string &interfaceName)
    {
        try
        {
            std::string connectionName = getConnectionName(interfaceName);
            std::string command = "nmcli con mod '" + connectionName + "' ipv4.method auto";
            int result = system(command.c_str());
            if (result != 0)
            {
                common::OperationLogger::logFuntionError("enableDHCP", interfaceName, "failure", "Failed to enable DHCP for " + interfaceName);
                return false;
            }

            // 重启网络连接以使 DHCP 生效
            command = "nmcli con up '" + connectionName + "'";
            result = system(command.c_str());
            return result == 0;
        }
        catch (const std::exception &ex)
        {
            common::OperationLogger::logSystemError("enableDHCP", interfaceName, "failure", "Error: " + std::string(ex.what()));
            return false;
        }
    }

    // 执行 shell 命令并获取输出
    std::string execCommand(const std::string &command)
    {
        std::array<char, 128> buffer;
        std::string result;
        std::shared_ptr<FILE> pipe(popen(command.c_str(), "r"), pclose);
        if (!pipe)
        {
            throw std::runtime_error("popen() failed!");
        }

        // 读取命令输出
        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
        {
            result += buffer.data();
        }
        return result;
    }

    // 根据接口名称获取连接名称
    std::string getConnectionName(const std::string &interfaceName)
    {
        std::string command = "nmcli -t -f DEVICE,NAME con show --active";
        std::string output = execCommand(command);

        std::istringstream outputStream(output);
        std::string line;
        while (std::getline(outputStream, line))
        {
            std::istringstream lineStream(line);
            std::string device, connection;
            std::getline(lineStream, device, ':');
            std::getline(lineStream, connection, ':');

            if (device == interfaceName)
            {
                return connection;
            }
        }

        throw std::runtime_error("No active connection found for interface: " + interfaceName);
    }

public:
    ENDPOINT("GET", "/api/network/configs", getNetworkConf)
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::List<oatpp::Object<NetworkConfDto>>>>::createShared();
        resDto->data = getNetworkConfs();

        common::OperationLogger::logFuntionInfo("getNetworkConf", "all", resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("PUT", "/api/network/conf", updateNetworkConf, BODY_DTO(oatpp::Object<NetworkConfDto>, networkConfDto))
    {

        auto resDto = oatpp::Object<ResponseDto<Boolean>>::createShared();
        if (networkConfDto->dhcp)
        {
            enableDHCP(networkConfDto->networkCard);
            return createDtoResponse(Status::CODE_200, resDto);
        }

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

        common::OperationLogger::logFuntionInfo("updateNetworkConf", "dhcp " + networkConfDto->dhcp, resDto->success ? "failure" : "success");
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif