#include "Storage.h"
#include "../../common/utils/Logger.h"
#include <fstream>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>

Storage* Storage::instance = nullptr;
std::mutex Storage::mutex;

Storage::Storage() : dataDir("./server/storage/data"), usersFile("users.txt") {}

Storage::~Storage() {
    saveUsers();
}

Storage& Storage::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new Storage();
    }
    return *instance;
}

bool Storage::initialize(const std::string& dataDirectory) {
    dataDir = dataDirectory;
    usersFile = dataDir + "/users.txt";
    
    // Create data directory if it doesn't exist
    struct stat st;
    if (stat(dataDir.c_str(), &st) != 0) {
        if (mkdir(dataDir.c_str(), 0755) != 0) {
            LOG_ERROR("Failed to create data directory: " + dataDir);
            return false;
        }
    }
    
    return loadUsers();
}

bool Storage::loadUsers() {
    std::ifstream file(usersFile);
    if (!file) {
        LOG_INFO("No existing users file found, starting fresh");
        return true; // Not an error, just no users yet
    }
    
    std::string line;
    int count = 0;
    
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        std::istringstream iss(line);
        std::string username, password;
        
        if (std::getline(iss, username, '|') && std::getline(iss, password, '|')) {
            users[username] = User(username, password);
            count++;
        }
    }
    
    file.close();
    LOG_INFO("Loaded " + std::to_string(count) + " users from storage");
    return true;
}

bool Storage::saveUsers() {
    std::ofstream file(usersFile, std::ios::trunc);
    if (!file) {
        LOG_ERROR("Failed to open users file for writing: " + usersFile);
        return false;
    }
    
    file << "# Users database - Format: username|password\n";
    
    for (const auto& pair : users) {
        const User& user = pair.second;
        file << user.username << "|" << user.password << "\n";
    }
    
    file.close();
    return true;
}

bool Storage::createUser(const std::string& username, const std::string& password) {
    std::lock_guard<std::mutex> lock(mutex);
    
    if (users.find(username) != users.end()) {
        return false; // User already exists
    }
    
    users[username] = User(username, password);
    saveUsers();
    
    LOG_INFO("Created new user: " + username);
    return true;
}

bool Storage::validateUser(const std::string& username, const std::string& password) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = users.find(username);
    if (it == users.end()) {
        return false;
    }
    
    return it->second.password == password;
}

bool Storage::userExists(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex);
    return users.find(username) != users.end();
}

bool Storage::setUserOnline(const std::string& username, bool online) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = users.find(username);
    if (it == users.end()) {
        return false;
    }
    
    it->second.online = online;
    LOG_INFO("User " + username + " is now " + (online ? "online" : "offline"));
    return true;
}

bool Storage::isUserOnline(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = users.find(username);
    if (it == users.end()) {
        return false;
    }
    
    return it->second.online;
}

std::vector<std::string> Storage::getOnlineUsers() {
    std::lock_guard<std::mutex> lock(mutex);
    
    std::vector<std::string> onlineUsers;
    for (const auto& pair : users) {
        if (pair.second.online) {
            onlineUsers.push_back(pair.first);
        }
    }
    
    return onlineUsers;
}

std::vector<std::string> Storage::getAllUsers() {
    std::lock_guard<std::mutex> lock(mutex);
    
    std::vector<std::string> allUsers;
    for (const auto& pair : users) {
        allUsers.push_back(pair.first);
    }
    
    return allUsers;
}
