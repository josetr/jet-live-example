#include <atomic>
#include <chrono>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include <jet/live/ILiveListener.hpp>
#include <jet/live/Live.hpp>
#include <jet/live/LiveConfig.hpp>

#include "greeter.hpp"

namespace
{
    class ConsoleLiveListener final : public jet::ILiveListener
    {
    public:
        void onLog(jet::LogSeverity severity, const std::string &message) override
        {
            const char *label = nullptr;
            switch (severity)
            {
            case jet::LogSeverity::kDebug:
                return;
            case jet::LogSeverity::kInfo:
                label = "info";
                break;
            case jet::LogSeverity::kWarning:
                label = "warning";
                break;
            case jet::LogSeverity::kError:
                label = "error";
                break;
            }

            std::cout << "[jet-live:" << label << "] " << message << std::endl;
        }

        void onCodePreLoad() override
        {
            std::cout << "[app] preparing reload" << std::endl;
        }

        void onCodePostLoad() override
        {
            std::cout << "[app] reload finished" << std::endl;
        }
    };

    class CommandInbox
    {
    public:
        void set(std::string command)
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_command = std::move(command);
            m_command.size();
        }

        std::string take()
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            auto command = std::move(m_command);
            m_command.clear();
            return command;
        }

    private:
        std::mutex m_mutex;
        std::string m_command;
    };
}

int main()
{
    auto commandInbox = std::make_shared<CommandInbox>();
    auto running = std::make_shared<std::atomic_bool>(true);

    jet::LiveConfig config;
    config.workerThreadsCount = 2;

    auto live = std::make_unique<jet::Live>(std::make_unique<ConsoleLiveListener>(), config);

    while (!live->isInitialized())
    {
        live->update();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::thread inputThread{[commandInbox, running]
                            {
                                std::string command;
                                while (*running && std::getline(std::cin, command))
                                {
                                    commandInbox->set(std::move(command));
                                    command.clear();
                                }
                            }};

    std::cout << "Commands: reload, exit" << std::endl;
    std::cout << "Edit src/greeter.cpp, wait for compilation logs, then type reload." << std::endl;

    int frame = 0;
    while (*running)
    {
        live->update();

        const auto command = commandInbox->take();
        if (command == "reload")
        {
            live->tryReload();
        }
        else if (command == "exit")
        {
            *running = false;
        }

        std::cout << makeGreeting(frame++) << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    inputThread.detach();
    return 0;
}
