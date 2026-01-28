#ifndef CLIENT_H
#define CLIENT_H

#include "../network/Socket.h"
#include "../../common/protocol/Packet.h"
#include "../cli/CommandParser.h"
#include <string>
#include <thread>
#include <atomic>
#include <mutex>

class Client {
private:
    Socket* socket;
    std::string serverHost;
    int serverPort;
    
    std::thread* receiveThread;
    std::atomic<bool> running;
    std::atomic<bool> connected;
    std::atomic<bool> authenticated;
    std::mutex sendMutex;
    
    std::string currentUsername;
    
    void receiveMessages();
    void processCommand(const Command& command);
    
    // Command handlers
    void handleSignup(const Command& command);
    void handleLogin(const Command& command);
    void handleLogout(const Command& command);
    void handleDM(const Command& command);
    void handleSendFile(const Command& command);
    void handleOnlineUsers(const Command& command);
    void handleHelp(const Command& command);
    void handleQuit(const Command& command);
    
    // Network operations
    bool sendPacket(const Packet& packet);
    Packet receivePacket();
    
public:
    Client(const std::string& host = "127.0.0.1", int port = 8080);
    ~Client();
    
    bool connectToServer();
    void disconnect();
    void run();
    
    bool isConnected() const;
    bool isAuthenticated() const;
    std::string getUsername() const;
};

#endif // CLIENT_H
