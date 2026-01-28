#ifndef MESSAGE_ROUTER_H
#define MESSAGE_ROUTER_H

#include "../../common/protocol/Packet.h"
#include <string>
#include <map>
#include <mutex>

// Forward declaration
class ClientHandler;

class MessageRouter {
private:
    static MessageRouter* instance;
    static std::mutex mutex;
    
    std::map<std::string, ClientHandler*> clientHandlers;
    
    MessageRouter();
    ~MessageRouter();
    
public:
    static MessageRouter& getInstance();
    
    // Client registration
    void registerClient(const std::string& username, ClientHandler* handler);
    void unregisterClient(const std::string& username);
    
    // Message routing
    bool routeDirectMessage(const std::string& sender, const std::string& recipient, const std::string& message);
    Packet getOnlineUsersList();
    
    // Query
    bool isClientOnline(const std::string& username);
    ClientHandler* getClientHandler(const std::string& username);
    
    // Delete copy constructor and assignment operator
    MessageRouter(const MessageRouter&) = delete;
    MessageRouter& operator=(const MessageRouter&) = delete;
};

#endif // MESSAGE_ROUTER_H
