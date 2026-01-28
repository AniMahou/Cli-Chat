#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include "../network/Socket.h"
#include "../../common/protocol/Packet.h"
#include "../auth/AuthManager.h"
#include <string>
#include <thread>
#include <atomic>
#include <mutex>

class ClientHandler {
private:
    Socket* socket;
    std::thread* handlerThread;
    std::atomic<bool> running;
    std::mutex sendMutex;
    
    AuthManager& authManager;
    
    std::string username;
    bool authenticated;
    
    void handleClient();
    void processPacket(const Packet& packet);
    
    // Packet handlers
    void handleSignupRequest(const Packet& packet);
    void handleLoginRequest(const Packet& packet);
    void handleLogoutRequest(const Packet& packet);
    void handleDMRequest(const Packet& packet);
    void handleFileRequest(const Packet& packet);
    void handleFileChunk(const Packet& packet);
    void handleOnlineUsersRequest(const Packet& packet);
    
public:
    ClientHandler(Socket* clientSocket);
    ~ClientHandler();
    
    void start();
    void stop();
    
    bool sendPacket(const Packet& packet);
    Packet receivePacket();
    
    std::string getUsername() const;
    bool isAuthenticated() const;
    Socket* getSocket() const;
};

#endif // CLIENT_HANDLER_H
