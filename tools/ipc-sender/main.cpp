// Standalone IPC sender for Technorino/Chatterino
// Sends JSON messages to a Boost.Interprocess message queue.
// Usage: technorino-ipc [--queue NAME] <select|follow> <channel>
//        technorino-ipc [--queue NAME] <select|follow> <twitch|kick> <channel>
//        technorino-ipc [--queue NAME] sidebar

#include <boost/interprocess/ipc/message_queue.hpp>

#include <iostream>
#include <string>

namespace boost_ipc = boost::interprocess;

// Match Technorino's shared dir override (Paths.cpp uses /tmp on Linux)
namespace boost::interprocess::ipcdetail {
void get_shared_dir(std::string &shared_dir)
{
    shared_dir = "/tmp";
}
}  // namespace boost::interprocess::ipcdetail

int main(int argc, char *argv[])
{
    std::string queueName = "chatterino_gui";
    int argIdx = 1;

    // Parse --queue flag
    if (argc > 2 && std::string(argv[1]) == "--queue")
    {
        queueName = argv[2];
        argIdx = 3;
    }

    if (argIdx >= argc)
    {
        std::cerr
            << "Usage: technorino-ipc [--queue NAME] <select|follow> "
               "<channel>\n"
            << "       technorino-ipc [--queue NAME] <select|follow> "
               "<twitch|kick> <channel>\n"
            << "       technorino-ipc [--queue NAME] sidebar\n"
            << "\n"
            << "Send IPC messages to Technorino/Chatterino instances.\n"
            << "\n"
            << "Options:\n"
            << "  --queue NAME  Target queue name (default: chatterino_gui)\n"
            << "\n"
            << "Actions:\n"
            << "  select <channel>                Switch to or create a Twitch tab in the main window\n"
            << "  select <twitch|kick> <channel> Switch to or create a provider-specific tab in the main window\n"
            << "  follow <channel>                Update Twitch /watching and focus/create sidebar tab\n"
            << "  follow <twitch|kick> <channel> Update provider watching state and focus/create sidebar tab\n"
            << "  sidebar                         Ensure/show the integrated sidebar window\n";
        return 1;
    }

    std::string action = argv[argIdx];
    std::string provider = "twitch";
    std::string channel;

    if (action == "select" || action == "follow")
    {
        if (argIdx + 1 >= argc)
        {
            std::cerr << "Action '" << action
                      << "' requires a <channel> argument\n";
            return 1;
        }

        if (argIdx + 2 < argc)
        {
            std::string maybeProvider = argv[argIdx + 1];
            if (maybeProvider == "twitch" || maybeProvider == "kick")
            {
                provider = maybeProvider;
                channel = argv[argIdx + 2];
            }
            else
            {
                std::cerr << "Unknown provider: " << maybeProvider
                          << " (expected twitch or kick)\n";
                return 1;
            }
        }
        else
        {
            channel = argv[argIdx + 1];
        }

        if (channel.empty())
        {
            std::cerr << "Action '" << action
                      << "' requires a <channel> argument\n";
            return 1;
        }
    }

    // Build JSON message
    std::string json;
    if (action == "select")
    {
        json = R"({"action":"select","type":")" + provider +
               R"(","name":")" + channel + R"("})";
    }
    else if (action == "follow")
    {
        json = R"({"action":"follow","type":")" + provider +
               R"(","name":")" + channel + R"("})";
    }
    else if (action == "sidebar")
    {
        json = R"({"action":"sidebar"})";
    }
    else
    {
        std::cerr << "Unknown action: " << action << "\n";
        return 1;
    }

    // Send to queue
    try
    {
        boost_ipc::message_queue mq(boost_ipc::open_only, queueName.c_str());
        mq.try_send(json.data(), json.size(), 1);
    }
    catch (boost_ipc::interprocess_exception &ex)
    {
        std::cerr << "IPC error (is Technorino running?): " << ex.what()
                  << "\n";
        return 2;
    }

    return 0;
}
