#include "core/Server.h"
#include "../common/utils/Logger.h"
#include <iostream>
#include <csignal>
#include <cstdlib>

// Global server instance for signal handling
Server* globalServer = nullptr;

void signalHandler(int signal) {
    std::cout << "\n\nReceived signal " << signal << ", shutting down...\n";
    if (globalServer) {
        globalServer->stop();
    }
    exit(0);
}

int main(int argc, char* argv[]) {
    // Configure logger
    Logger& logger = Logger::getInstance();
    logger.setLogLevel(LogLevel::INFO);
    logger.enableConsoleOutput(true);
    logger.enableFileOutput(true, "server.log");
    
    // Parse port from command line (default: 8080)
    int port = 8080;
    if (argc > 1) {
        port = std::atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            std::cerr << "Invalid port number. Using default: 8080\n";
            port = 8080;
        }
    }
    
    // Create and initialize server
    Server server(port);
    globalServer = &server;
    
    // Register signal handlers
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    // Initialize and start server
    if (!server.initialize()) {
        LOG_FATAL("Failed to initialize server");
        return 1;
    }
    
    server.start();
    
    // Keep server running
    while (server.isRunning()) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    return 0;
}
