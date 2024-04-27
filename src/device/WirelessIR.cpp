#include "WirelessIR.hpp"

namespace device
{
    const std::string HEX_SID = "ffe0";
    const std::string HEX_CID = "ffe1";
    const unsigned short int PACK_SIZE = 236;
    const unsigned char PACK_FOOTER = 0xfd;
    const unsigned char PACK_HEADER = 0xdf;

    WirelessIR::WirelessIR(const std::string &mac) : _learningSuccess(false),
                                                     _ble(std::move(BluetoothLE(mac))),
                                                     _cuuid(BluetoothUUID(HEX_CID)),
                                                     _suuid(BluetoothUUID(HEX_SID))
    {
    }

    void WirelessIR::activateLearningMode()
    {
        std::vector<unsigned char> learn_packet{0xfd, 0xfd, 0xf1, 0xf2, 0xdf};
        _ble.write(_commandCharacPtr.get(), learn_packet);
    }

    void WirelessIR::learningCommandcallback(std::vector<unsigned char> &data)
    {
        std::cout << "learningCommandcallback data length" << data.size() << std::endl;
        if (data.size() < PACK_SIZE)
        {
            return;
        }

        _learningData = util::Converter::unsignedCharToHexString(data);
        _learningSuccess = true;
        _cond_var.notify_all();
    }

    std::string WirelessIR::getLearningCmd()
    {
        _ble.connec();

        auto callback = std::bind(&WirelessIR::learningCommandcallback, this, std::placeholders::_1);
        _commandCharacPtr = _ble.findCharacteristic(_suuid, _cuuid);
        _commandCharacPtr->enable_value_notifications(callback);
        _learningSuccess = false;

        activateLearningMode();

        std::unique_lock<std::mutex> lock(_mtx);

        if (_cond_var.wait_for(lock, std::chrono::seconds(12), [this]
                               { return this->_learningSuccess; }))
        {
            return _learningData;
        }
        else
        {
            throw std::runtime_error("Learning timeout");
        }
    }

    bool WirelessIR::debugCommand(const std::string &command)
    {
        try
        {
            _ble.connec();

            _commandCharacPtr = _ble.findCharacteristic(_suuid, _cuuid);
            std::vector<unsigned char> learn_packet = util::Converter::hexStringToBytes(command);
            _ble.write(_commandCharacPtr.get(), learn_packet);
            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            return false;
        }
    }
}