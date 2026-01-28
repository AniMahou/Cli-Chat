#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <map>
#include <vector>
#include <mutex>

struct User {
    std::string username;
    std::string password;
    bool online;
    
    User() : online(false) {}
    User(const std::string& u, const std::string& p) 
        : username(u), password(p), online(false) {}
};

class Storage {
private:
    static Storage* instance;
    static std::mutex mutex;
    
    std::map<std::string, User> users;
    std::string dataDir;
    std::string usersFile;
    
    Storage();
    ~Storage();
    
    bool loadUsers();
    bool saveUsers();
    
public:
    static Storage& getInstance();
    
    // User management
    bool createUser(const std::string& username, const std::string& password);
    bool validateUser(const std::string& username, const std::string& password);
    bool userExists(const std::string& username);
    bool setUserOnline(const std::string& username, bool online);
    bool isUserOnline(const std::string& username);
    
    // Query
    std::vector<std::string> getOnlineUsers();
    std::vector<std::string> getAllUsers();
    
    // Initialization
    bool initialize(const std::string& dataDirectory);
    
    // Delete copy constructor and assignment operator
    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;
};

#endif // STORAGE_H
