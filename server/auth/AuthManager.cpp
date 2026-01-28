#include "AuthManager.h"
#include "../../common/utils/Logger.h"
#include "../../common/utils/Serializer.h"
#include <algorithm>

AuthManager* AuthManager::instance = nullptr;
std::mutex AuthManager::mutex;

AuthManager::AuthManager() : storage(Storage::getInstance()) {}

AuthManager::~AuthManager() {}

AuthManager& AuthManager::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new AuthManager();
    }
    return *instance;
}

std::pair<std::string, std::string> AuthManager::parseCredentials(const std::string& payload) {
    auto parts = Serializer::split(payload, '|');
    if (parts.size() >= 2) {
        return {Serializer::trim(parts[0]), Serializer::trim(parts[1])};
    }
    return {"", ""};
}

bool AuthManager::isValidUsername(const std::string& username) {
    if (username.length() < 3 || username.length() > 20) {
        return false;
    }
    
    // Only alphanumeric and underscore
    return std::all_of(username.begin(), username.end(), [](char c) {
        return std::isalnum(c) || c == '_';
    });
}

bool AuthManager::isValidPassword(const std::string& password) {
    return password.length() >= 4 && password.length() <= 50;
}

Packet AuthManager::handleSignup(const std::string& username, const std::string& password) {
    LOG_INFO("Signup request for username: " + username);
    
    // Validate username
    if (!isValidUsername(username)) {
        LOG_WARNING("Invalid username format: " + username);
        return Packet::createResponse(
            PacketType::SIGNUP_RESPONSE,
            StatusCode::ERROR_INVALID_PACKET,
            "Invalid username. Must be 3-20 characters, alphanumeric and underscore only."
        );
    }
    
    // Validate password
    if (!isValidPassword(password)) {
        LOG_WARNING("Invalid password format for user: " + username);
        return Packet::createResponse(
            PacketType::SIGNUP_RESPONSE,
            StatusCode::ERROR_INVALID_PACKET,
            "Invalid password. Must be 4-50 characters."
        );
    }
    
    // Check if user already exists
    if (storage.userExists(username)) {
        LOG_WARNING("User already exists: " + username);
        return Packet::createResponse(
            PacketType::SIGNUP_RESPONSE,
            StatusCode::ERROR_USER_EXISTS,
            "Username already taken."
        );
    }
    
    // Create user
    if (storage.createUser(username, password)) {
        LOG_INFO("User created successfully: " + username);
        return Packet::createResponse(
            PacketType::SIGNUP_RESPONSE,
            StatusCode::SUCCESS,
            "Signup successful! You can now login."
        );
    } else {
        LOG_ERROR("Failed to create user: " + username);
        return Packet::createResponse(
            PacketType::SIGNUP_RESPONSE,
            StatusCode::ERROR_INTERNAL,
            "Failed to create user. Please try again."
        );
    }
}

Packet AuthManager::handleLogin(const std::string& username, const std::string& password) {
    LOG_INFO("Login request for username: " + username);
    
    // Check if user is already online
    if (storage.isUserOnline(username)) {
        LOG_WARNING("User already logged in: " + username);
        return Packet::createResponse(
            PacketType::LOGIN_RESPONSE,
            StatusCode::ERROR_ALREADY_LOGGED_IN,
            "User already logged in from another session."
        );
    }
    
    // Validate credentials
    if (!storage.validateUser(username, password)) {
        LOG_WARNING("Invalid credentials for user: " + username);
        return Packet::createResponse(
            PacketType::LOGIN_RESPONSE,
            StatusCode::ERROR_AUTH_FAILED,
            "Invalid username or password."
        );
    }
    
    // Set user online
    storage.setUserOnline(username, true);
    LOG_INFO("User logged in successfully: " + username);
    
    return Packet::createResponse(
        PacketType::LOGIN_RESPONSE,
        StatusCode::SUCCESS,
        "Login successful! Welcome, " + username + "!"
    );
}

Packet AuthManager::handleLogout(const std::string& username) {
    LOG_INFO("Logout request for username: " + username);
    
    if (!storage.userExists(username)) {
        return Packet::createResponse(
            PacketType::LOGOUT_RESPONSE,
            StatusCode::ERROR_USER_NOT_FOUND,
            "User not found."
        );
    }
    
    storage.setUserOnline(username, false);
    LOG_INFO("User logged out: " + username);
    
    return Packet::createResponse(
        PacketType::LOGOUT_RESPONSE,
        StatusCode::SUCCESS,
        "Logout successful. Goodbye!"
    );
}
