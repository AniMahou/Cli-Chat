#include <csignal>
#include "core/Server.h"
#include "../common/utils/Logger.h"

// Global pointer for graceful shutdown
Server* g_server = nullptr;

void signalHandler(int signum) {
    Logger::info("[SERVER] Signal received. Shutting down...");
    if (g_server) {
        g_server->stop();
    }
    std::exit(signum);
}

int main() {
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    Logger::info("[SERVER] Starting CLI Chat Server...");

    const int port = 5000;

    Server server(port);
    g_server = &server;

    Logger::info("[SERVER] Listening on port " + std::to_string(port));

    server.start();   // blocking

    return 0;
}
