#include "BluetoothSender.hpp"

namespace core
{
    const int64_t MIN_SEND_INTERNAL_TIME = 730;

    BluetoothSender::BluetoothSender() : _stopFlag(false)
    {
        _senderThread = std::thread(&BluetoothSender::processQueue, this);
    }

    BluetoothSender::~BluetoothSender()
    {
        release();
    }

    BluetoothSender &BluetoothSender::getIns()
    {
        static BluetoothSender instance;
        return instance;
    }

    void BluetoothSender::enqueue(const BluetoothAction &action)
    {
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _queue.push(action);
        }
        _condVar.notify_one();
    }

    void BluetoothSender::release()
    {
        _stopFlag.store(true);
        _condVar.notify_one();

        if (_senderThread.joinable())
        {
            _senderThread.join();
        }
    }

    void BluetoothSender::processQueue()
    {
        while (!_stopFlag.load())
        {
            BluetoothAction action;
            {
                std::unique_lock<std::mutex> locker(_mutex);

                if (_stopFlag.load())
                    break;

                if (_queue.empty())
                {
                    _lastSendTime.clear();
                    _condVar.wait(locker);
                }

                action = _queue.front();
                _queue.pop();
            }
            sendCode(action);
        }
    }

    void BluetoothSender::sendCode(BluetoothAction &action)
    {
        std::cout << "sendCode" << std::endl;
        auto success = core::BLEManager::getIns()->connect(action.macAddress);
        if (success)
        {
            time_point currentTime = std::chrono::system_clock::now();
            if (_lastSendTime.count(action.macAddress) == 0)
            {
                _lastSendTime[action.macAddress] = {};
            }

            time_point lastTime = _lastSendTime[action.macAddress];
            std::chrono::duration<double> elapsed_time = currentTime - lastTime;
            auto interval = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed_time).count();
            if (interval > MIN_SEND_INTERNAL_TIME)
            {
                core::BLEManager::getIns()->writeValue(action);
                _lastSendTime[action.macAddress] = currentTime;
            }
            else
            {
                std::lock_guard<std::mutex> lock(_mutex);
                _queue.push(action);
            }
        }
        else
        {
            common::OperationLogger::logFuntionError("sendCode", "BluetoothSender", "failed", action.macAddress + " Bluetooth connection failed, stop the following actions");
        }
    }
}