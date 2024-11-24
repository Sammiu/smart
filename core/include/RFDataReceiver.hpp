#ifndef RF_DATA_RECEIVER_HPP
#define RF_DATA_RECEIVER_HPP

#include "dal/PanelKeyLogDal.hpp"
#include "dal/RFrequencyDal.hpp"
#include "dal/SceneTriggerDal.hpp"
#include "WirelessRF.hpp"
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
            if (dataAccess::RFrequencyDal().getConfigByCommand(data, rfrequency))
            {
                dataAccess::PanelKeyLogModel keyLog;
                keyLog.number = rfrequency.value;
                keyLog.thingId = rfrequency.deviceId;
                keyLog.attr = rfrequency.attr;
                dataAccess::PanelKeyLogDal().insertData(keyLog);
                auto sceneIds = dataAccess::SceneTriggerDal().retrieveSceneForTrigger(rfrequency.deviceId, rfrequency.value);
                for (auto &sceneId : sceneIds)
                {
                    try
                    {
                        SceneService().execute(sceneId, "smart_device_trigger");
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