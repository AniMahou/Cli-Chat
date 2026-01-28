#include "Server.h"
#include "../../common/utils/Logger.h"
#include "../storage/Storage.h"
#include "../files/FileTransfer.h"
#include <algorithm>
#include <chrono>
#include <thread>

Server::Server(int serverPort) 
    : serverSocket(nullptr), port(serverPort), running(false), acceptThread(nullptr) {
}

Server::~Server() {
    stop();
}

bool Server::initialize() {
    LOG_INFO("Initializing server on port " + std::to_string(port));
    
    // Initialize storage
    if (!Storage::getInstance().initialize("./server/storage/data")) {
        LOG_ERROR("Failed to initialize storage");
        return false;
    }
    
    // Initialize file transfer
    if (!FileTransfer::getInstance().initialize("./server/storage/transfers")) {
        LOG_ERROR("Failed to initialize file transfer");
        return false;
    }
    
    // Create server socket
    try {
        serverSocket = new Socket();
        serverSocket->setReuseAddr(true);
        
        if (!serverSocket->bind(port)) {
            LOG_ERROR("Failed to bind to port " + std::to_string(port));
            return false;
        }
        
        if (!serverSocket->listen()) {
            LOG_ERROR("Failed to listen on port " + std::to_string(port));
            return false;
        }
        
        LOG_INFO("Server initialized successfully");
        return true;
        
    } catch (const std::exception& e) {
        LOG_ERROR("Server initialization failed: " + std::string(e.what()));
        return false;
    }
}

void Server::start() {
    if (running) {
        LOG_WARNING("Server is already running");
        return;
    }
    
    running = true;
    acceptThread = new std::thread(&Server::acceptClients, this);
    
    LOG_INFO("Server started on port " + std::to_string(port));
    std::cout << "\n=================================\n";
    std::cout << "  Chat Server Running\n";
    std::cout << "  Port: " << port << "\n";
    std::cout << "  Press Ctrl+C to stop\n";
    std::cout << "=================================\n\n";
}

void Server::stop() {
    if (!running) {
        return;
    }
    
    LOG_INFO("Stopping server...");
    running = false;
    
    // Wait for accept thread
    if (acceptThread && acceptThread->joinable()) {
        acceptThread->join();
        delete acceptThread;
        acceptThread = nullptr;
    }
    
    // Stop all clients
    {
        std::lock_guard<std::mutex> lock(clientsMutex);
        for (auto client : clients) {
            client->stop();
            delete client;
        }
        clients.clear();
    }
    
    // Close server socket
    if (serverSocket) {
        serverSocket->close();
        delete serverSocket;
        serverSocket = nullptr;
    }
    
    LOG_INFO("Server stopped");
}

void Server::acceptClients() {
    LOG_INFO("Accept thread started");
    
    while (running) {
        Socket* clientSocket = serverSocket->accept();
        
        if (clientSocket == nullptr) {
            if (running) {
                LOG_WARNING("Failed to accept client connection");
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }
        
        // Create client handler
        ClientHandler* handler = new ClientHandler(clientSocket);
        handler->start();
        
        {
            std::lock_guard<std::mutex> lock(clientsMutex);
            clients.push_back(handler);
        }
        
        LOG_INFO("New client connected. Total clients: " + std::to_string(clients.size()));
        
        // Cleanup disconnected clients periodically
        cleanupDisconnectedClients();
    }
    
    LOG_INFO("Accept thread stopped");
}

void Server::cleanupDisconnectedClients() {
    std::lock_guard<std::mutex> lock(clientsMutex);
    
    clients.erase(
        std::remove_if(clients.begin(), clients.end(),
            [](ClientHandler* client) {
                if (!client->getSocket()->connected()) {
                    client->stop();
                    delete client;
                    return true;
                }
                return false;
            }),
        clients.end()
    );
}

bool Server::isRunning() const {
    return running;
}

int Server::getPort() const {
    return port;
}

size_t Server::getClientCount() const {
    return clients.size();
}
