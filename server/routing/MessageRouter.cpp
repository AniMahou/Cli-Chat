#include "MessageRouter.h"
#include "../core/ClientHandler.h"
#include "../../common/utils/Logger.h"
#include "../../common/utils/Serializer.h"

MessageRouter* MessageRouter::instance = nullptr;
std::mutex MessageRouter::mutex;

MessageRouter::MessageRouter() {}

MessageRouter::~MessageRouter() {}

MessageRouter& MessageRouter::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new MessageRouter();
    }
    return *instance;
}

void MessageRouter::registerClient(const std::string& username, ClientHandler* handler) {
    std::lock_guard<std::mutex> lock(mutex);
    clientHandlers[username] = handler;
    LOG_INFO("Registered client in router: " + username);
}

void MessageRouter::unregisterClient(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex);
    clientHandlers.erase(username);
    LOG_INFO("Unregistered client from router: " + username);
}

bool MessageRouter::routeDirectMessage(const std::string& sender, const std::string& recipient, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = clientHandlers.find(recipient);
    if (it == clientHandlers.end()) {
        LOG_WARNING("Cannot route message: recipient " + recipient + " not found");
        return false;
    }
    
    // Create notification packet
    std::string notification = sender + "|" + message;
    Packet packet(PacketType::DM_NOTIFY, notification);
    
    // Send to recipient
    bool success = it->second->sendPacket(packet);
    
    if (success) {
        LOG_INFO("Message routed from " + sender + " to " + recipient);
    } else {
        LOG_ERROR("Failed to route message from " + sender + " to " + recipient);
    }
    
    return success;
}

Packet MessageRouter::getOnlineUsersList() {
    std::lock_guard<std::mutex> lock(mutex);
    
    std::vector<std::string> usernames;
    for (const auto& pair : clientHandlers) {
        usernames.push_back(pair.first);
    }
    
    std::string userList = Serializer::join(usernames, ",");
    return Packet(PacketType::ONLINE_USERS_RESPONSE, userList);
}

bool MessageRouter::isClientOnline(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex);
    return clientHandlers.find(username) != clientHandlers.end();
}

ClientHandler* MessageRouter::getClientHandler(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = clientHandlers.find(username);
    if (it != clientHandlers.end()) {
        return it->second;
    }
    return nullptr;
}
