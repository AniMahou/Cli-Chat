#ifndef SERVER_H
#define SERVER_H

#include "../network/Socket.h"
#include "ClientHandler.h"
#include <vector>
#include <atomic>
#include <thread>

class Server {
private:
    Socket* serverSocket;
    int port;
    std::atomic<bool> running;
    std::thread* acceptThread;
    
    std::vector<ClientHandler*> clients;
    std::mutex clientsMutex;
    
    void acceptClients();
    void cleanupDisconnectedClients();
    
public:
    Server(int serverPort = 8080);
    ~Server();
    
    bool initialize();
    void start();
    void stop();
    
    bool isRunning() const;
    int getPort() const;
    size_t getClientCount() const;
};

#endif // SERVER_H
