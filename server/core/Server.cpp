#include "Server.h"
#include "../network/Listener.h"
#include "../core/ClientHandler.h"
#include "../../common/utils/Logger.h"
#include <unistd.h>

Server::Server(int port) : port(port), running(false) {}

void Server::start() {
    running = true;
    Listener listener(port);
    
    while (running) {
        int clientFd = listener.acceptClient();
        if (clientFd < 0) {
            continue;
        }

        Logger::info(">>> New Connection Detected! FD: " + std::to_string(clientFd));

        // Create thread and DETACH it immediately
        std::thread t([this, clientFd]() {
            Logger::info("Thread started for FD: " + std::to_string(clientFd));
            ClientHandler handler(clientFd, &router);
            handler.handle();
            close(clientFd);
            Logger::info("Thread finished/Closed FD: " + std::to_string(clientFd));
        });
        
        t.detach(); // This is the magic line you are missing
    }
}

void Server::stop() {
    running = false;
}
