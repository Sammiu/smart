#include "WirelessIR.hpp"

namespace device
{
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
        std::string commandData(learn_packet.begin(), learn_packet.end());
        core::BluetoothAction action(_mac, commandData);
        core::BLEManager::getIns()->writeValue(action);
    }

    void WirelessIR::learningCommandcallback(std::string command)
    {
        _receiveByteArray.append(command);
        if (_receiveByteArray.size() == PACK_SIZE)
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
            _receiveByteArray.clear();
            _learningData = hexStringStream.str();
            _learningSuccess = true;
            _cond_var.notify_all();
        }
    }

    std::string WirelessIR::getLearningCmd()
    {
        auto callback = std::make_shared<core::NotifyCallback>(std::bind(&WirelessIR::learningCommandcallback, this, std::placeholders::_1));
        core::BluetoothAction action(_mac);
        auto success = core::BLEManager::getIns()->connect(_mac);
        if (success)
        {
            core::BLEManager::getIns()->putNotification(action, callback);
            _learningSuccess = false;

            activateLearningMode();

            std::unique_lock<std::mutex> lock(_mtx);

            if (_cond_var.wait_for(lock, std::chrono::seconds(60), [this]
                                   { return this->_learningSuccess; }))
            {
                return _learningData;
            }
            else
                throw std::runtime_error("Learning timeout");
        }
        throw std::runtime_error("failed to connect peripheral.");
    }
}