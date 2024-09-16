#ifndef BLUETOOTH_SENDER_HPP
#define BLUETOOTH_SENDER_HPP

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <unordered_map>

#include "BluetoothAction.hpp"
#include "BLEManager.hpp"
#include "util/OperationLogger.hpp"

namespace core
{
    extern const int64_t MIN_SEND_INTERNAL_TIME;

    using time_point = std::chrono::system_clock::time_point;

    class BluetoothSender
    {
    private:
        std::atomic<bool> _stopFlag;
        std::condition_variable _condVar;
        std::mutex _mutex;
        std::thread _senderThread;
        std::queue<BluetoothAction> _queue;
        std::unordered_map<std::string, time_point> _lastSendTime;

    public:
        BluetoothSender(/* args */);
        ~BluetoothSender();

        static BluetoothSender &getIns();
        void enqueue(const BluetoothAction &action);
        void release();

    private:
        void processQueue();
        void sendCode(BluetoothAction &action);
        void sendCodeForResult(std::string command);
    };
}

#endif