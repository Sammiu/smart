#include "WirelessIR.hpp"

namespace device
{
    const std::string SUUID = "0000ffe0-0000-1000-8000-00805f9b34fb";
    const std::string CUUID = "0000ffe1-0000-1000-8000-00805f9b34fb";
    const unsigned short int PACK_SIZE = 236;
    const unsigned char PACK_FOOTER = 0xfd;
    const unsigned char PACK_HEADER = 0xdf;

    WirelessIR::WirelessIR(const std::string &mac) : _learningSuccess(false),
                                                     _mac(mac)
    {
    }

    void WirelessIR::activateLearningMode()
    {
        std::vector<unsigned char> learn_packet{0xfd, 0xfd, 0xf1, 0xf2, 0xdf};
        ble::BLELinkInfo linkInfo(_mac, SUUID, CUUID);
        ble::BLEManager::getIns()->writeValue(linkInfo, std::string(learn_packet.begin(), learn_packet.end()));
    }

    void WirelessIR::learningCommandcallback(std::string command) 
    {
        std::stringstream hexStringStream;
        for (size_t i = 0; i < command.size(); ++i)
        {
            hexStringStream << std::hex << std::setw(2) << std::setfill('0') << static_cast<uint32_t>(static_cast<uint8_t>(command[i]));
            if (i != command.size() - 1)
            {
                hexStringStream << " ";
            }
        }
        _learningData = hexStringStream.str();
        _learningSuccess = true;
        _cond_var.notify_all();
    }

    std::string WirelessIR::getLearningCmd()
    {

        auto callback = std::make_shared<ble::NotifyCallback>(std::bind(&WirelessIR::learningCommandcallback, this, std::placeholders::_1));
        ble::BLELinkInfo linkInfo(_mac, SUUID, CUUID);
        ble::BLEManager::getIns()->connect(_mac);
        ble::BLEManager::getIns()->putNotification(linkInfo, callback);
        _learningSuccess = false;

        activateLearningMode();

        std::unique_lock<std::mutex> lock(_mtx);

        if (_cond_var.wait_for(lock, std::chrono::seconds(60), [this]
                               { return this->_learningSuccess; }))
        {
            return _learningData;
        }
        else
        {
            throw std::runtime_error("Learning timeout");
        }

        return "";
    }

    bool WirelessIR::debugCommand(const std::string &command)
    {
        try
        {
            ble::BLELinkInfo linkInfo(_mac, SUUID, CUUID);

            std::string packet = util::Converter::hexStringToBytes(command);
            ble::BLEManager::getIns()->connect(_mac);
            ble::BLEManager::getIns()->writeValue(linkInfo, std::move(packet));
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }

        return false;
    }
}