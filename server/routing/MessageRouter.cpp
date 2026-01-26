#include "MessageRouter.h"
#include "../network/Socket.h"
#include "../../common/utils/Logger.h"

void MessageRouter::registerClient(const std::string& username, int fd) {
    std::lock_guard<std::mutex> lock(mtx); // Protect the map
    activeClients[username] = fd;
}

void MessageRouter::unregisterClient(const std::string& username) {
    activeClients.erase(username);
}

void MessageRouter::routeDirect(const std::string& to, const std::vector<char>& data) {
    std::lock_guard<std::mutex> lock(mtx); // Protect the map
    if (activeClients.find(to) == activeClients.end()) {
        Logger::info("DM dropped: " + to + " is offline");
        
        return;
    }
    Socket sock(activeClients[to]);
    sock.sendBytes(data);
}

