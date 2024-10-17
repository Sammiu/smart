#ifndef RF_DATA_RECEIVER_HPP
#define RF_DATA_RECEIVER_HPP

#include "WirelessRF.hpp"
#include "RFrequencyService.hpp"
#include "SceneService.hpp"
#include "util/OperationLogger.hpp"

namespace core
{
    class RFDataReceiver
    {
    private:
        WirelessRF _wirelessRF;
        std::shared_ptr<ReceiverCallback> callback;

    public:
        RFDataReceiver(std::string &portName, int &baudRate) : _wirelessRF(WirelessRF(portName, baudRate)) {}

        void start()
        {
            callback = std::make_shared<ReceiverCallback>(std::bind(&RFDataReceiver::receiveRFData, this, std::placeholders::_1));
            _wirelessRF.openPort();
            _wirelessRF.runAsyncReceiver(callback);
        }

        void stop()
        {
            _wirelessRF.terminate();
        }

    private:
        void receiveRFData(const std::string &data)
        {
            dataAccess::RFrequencyModel rfrequency;
            if (RFrequencyService().getConfigByCommand(data, rfrequency))
            {
                SceneService sceneServ;
                auto sceneIds = sceneServ.retrieveSceneForTrigger(rfrequency.deviceId, rfrequency.value);
                for (auto &sceneId : sceneIds)
                {
                    try
                    {
                        sceneServ.execute(sceneId, "smart_device_trigger");
                    }
                    catch (const std::exception &e)
                    {
                        common::OperationLogger::logSystemError("receiveRFData", "scene execute", "error", e.what());
                    }
                }
            }
        }
    };
}

#endif