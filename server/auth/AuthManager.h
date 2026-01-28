#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H

#include "../../common/protocol/Packet.h"
#include "../storage/Storage.h"
#include <string>
#include <mutex>

class AuthManager {
private:
    static AuthManager* instance;
    static std::mutex mutex;
    
    Storage& storage;
    
    AuthManager();
    ~AuthManager();
    
    std::pair<std::string, std::string> parseCredentials(const std::string& payload);
    
public:
    static AuthManager& getInstance();
    
    // Authentication operations
    Packet handleSignup(const std::string& username, const std::string& password);
    Packet handleLogin(const std::string& username, const std::string& password);
    Packet handleLogout(const std::string& username);
    
    // Validation
    bool isValidUsername(const std::string& username);
    bool isValidPassword(const std::string& password);
    
    // Delete copy constructor and assignment operator
    AuthManager(const AuthManager&) = delete;
    AuthManager& operator=(const AuthManager&) = delete;
};

#endif // AUTH_MANAGER_H
