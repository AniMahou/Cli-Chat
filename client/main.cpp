#include "core/Client.h"
#include "cli/Display.h"
#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[]) {
    // Parse server address from command line
    std::string serverHost = "127.0.0.1";
    int serverPort = 8080;
    
    if (argc > 1) {
        serverHost = argv[1];
    }
    
    if (argc > 2) {
        serverPort = std::atoi(argv[2]);
        if (serverPort <= 0 || serverPort > 65535) {
            std::cerr << "Invalid port number. Using default: 8080\n";
            serverPort = 8080;
        }
    }
    
    // Create client
    Client client(serverHost, serverPort);
    
    // Connect to server
    if (!client.connectToServer()) {
        Display::showError("Failed to connect to server. Is the server running?");
        Display::showInfo("Usage: " + std::string(argv[0]) + " [server_ip] [server_port]");
        return 1;
    }
    
    // Run client
    client.run();
    
    return 0;
}
