#include "MessageHandler.h"
#include "../cli/Display.h"
#include "../../common/utils/Serializer.h"
#include <iostream>

void MessageHandler::handleIncomingMessage(const Packet& packet) {
    switch (packet.getType()) {
        case PacketType::DM_NOTIFY:
            handleDMNotification(packet);
            break;
            
        case PacketType::FILE_NOTIFY:
            handleFileNotification(packet);
            break;
            
        case PacketType::FILE_COMPLETE:
            handleFileComplete(packet);
            break;
            
        case PacketType::SIGNUP_RESPONSE:
            handleResponse(packet, "Signup");
            break;
            
        case PacketType::LOGIN_RESPONSE:
            handleResponse(packet, "Login");
            break;
            
        case PacketType::LOGOUT_RESPONSE:
            handleResponse(packet, "Logout");
            break;
            
        case PacketType::DM_RESPONSE:
            handleResponse(packet, "Message");
            break;
            
        case PacketType::FILE_RESPONSE:
            handleResponse(packet, "File Transfer");
            break;
            
        case PacketType::ONLINE_USERS_RESPONSE:
            handleResponse(packet, "Online Users");
            break;
            
        default:
            Display::showInfo("Received unknown packet type");
            break;
    }
}

void MessageHandler::handleDMNotification(const Packet& packet) {
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() >= 2) {
        std::string sender = parts[0];
        std::string message = parts[1];
        
        std::cout << "\n" << Display::COLOR_MAGENTA << "[DM from " << sender << "] " 
                  << Display::COLOR_RESET << message << std::endl;
        Display::showPrompt("");
    }
}

void MessageHandler::handleFileNotification(const Packet& packet) {
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() >= 3) {
        std::string sender = parts[0];
        std::string filename = parts[1];
        std::string filesize = parts[2];
        
        std::cout << "\n" << Display::COLOR_YELLOW << "[FILE from " << sender << "] " 
                  << Display::COLOR_RESET << "Receiving file: " << filename 
                  << " (" << filesize << " bytes)" << std::endl;
        Display::showPrompt("");
    }
}

void MessageHandler::handleFileComplete(const Packet& packet) {
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() >= 3) {
        std::string sender = parts[0];
        std::string filename = parts[1];
        std::string filepath = parts[2];
        
        std::cout << "\n";
        Display::showSuccess("File received from " + sender + ": " + filename);
        Display::showInfo("Saved to: " + filepath);
        Display::showPrompt("");
    }
}

void MessageHandler::handleResponse(const Packet& packet, const std::string& context) {
    std::string payload = packet.getPayloadAsString();
    
    // Special handling for online users - no status code format
    if (packet.getType() == PacketType::ONLINE_USERS_RESPONSE) {
        std::cout << "\n";
        if (!payload.empty()) {
            auto users = Serializer::split(payload, ',');
            Display::showInfo("Online users (" + std::to_string(users.size()) + "):");
            for (const auto& user : users) {
                std::cout << "  - " << Display::COLOR_GREEN << user << Display::COLOR_RESET << std::endl;
            }
        } else {
            Display::showInfo("No users currently online");
        }
        Display::showPrompt("");
        return;
    }
    
    // Standard response format: statusCode|message
    auto parts = Serializer::split(payload, '|');
    
    if (parts.empty()) {
        return;
    }
    
    uint32_t statusCode = std::stoul(parts[0]);
    std::string message = parts.size() > 1 ? parts[1] : "";
    
    std::cout << "\n";
    
    if (statusCode == static_cast<uint32_t>(StatusCode::SUCCESS)) {
        if (!message.empty()) {
            Display::showSuccess(message);
        }
    } else {
        if (!message.empty()) {
            Display::showError(message);
        } else {
            Display::showError(context + " failed (error code: " + std::to_string(statusCode) + ")");
        }
    }
    
    Display::showPrompt("");
}