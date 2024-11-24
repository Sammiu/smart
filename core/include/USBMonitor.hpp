#ifndef USB_MONITOR_HPP
#define USB_MONITOR_HPP

#include <thread>
#include <functional>
#include <string>
#include <sys/inotify.h>
#include <memory>

namespace core
{
    const short unsigned int USB_CONNECTED = 1;
    const short unsigned int USB_DISCONNECTED = 0;

    class USBMonitor
    {
        using Listener = std::function<void(const short unsigned int &status)>;

    private:
        bool _running;
        std::string _device;
        std::thread _monitorThread;
        Listener _listener;

    public:
        USBMonitor(const std::string &device, Listener listener)
            : _running(false),
              _device(device),
              _listener(listener) {};
        ~USBMonitor() { stop(); }

        void start()
        {
            _running = true;
            _monitorThread = std::thread(&USBMonitor::monitor, this);
        }

        void stop()
        {
            if (_running)
            {
                _running = false;
                if (_monitorThread.joinable())
                {
                    _monitorThread.join();
                }
            }
        }

    private:
        void monitor()
        {
            int fd = inotify_init();
            if (fd < 0)
            {
                perror("inotify_init");
                common::OperationLogger::logFuntionError("usb monitor", "", "inotify_init");
                return;
            }

            int wd = inotify_add_watch(fd, "/dev", IN_CREATE | IN_DELETE);
            if (wd < 0)
            {
                perror("inotify_add_watch");
                common::OperationLogger::logFuntionError("usb monitor", "", "inotify_add_watch");
                close(fd);
                return;
            }

            const int event_size = sizeof(struct inotify_event);
            const int buf_len = 1024 * (event_size + 16);
            char *buffer = new char[buf_len];

            while (_running)
            {
                int length = read(fd, buffer, buf_len);
                if (length < 0)
                {
                    perror("read");
                    common::OperationLogger::logFuntionError("usb monitor", "", "read");
                    break;
                }

                int i = 0;
                while (i < length)
                {
                    struct inotify_event *event = (struct inotify_event *)&buffer[i];
                    std::cout << "Event name: " << event->name << std::endl;
                    handle_event(event);
                    i += event_size + event->len;
                }
            }

            delete[] buffer;
            inotify_rm_watch(fd, wd);
            close(fd);
        }

        void handle_event(struct inotify_event *event)
        {
            if ((event->mask & IN_CREATE) && (_device == event->name))
            {
                _listener(USB_CONNECTED);
            }
            else if ((event->mask & IN_DELETE) && (_device == event->name))
            {
                _listener(USB_DISCONNECTED);
            }
        }
    };
}

#endif