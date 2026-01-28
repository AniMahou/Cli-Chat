#include "ClientHandler.h"
#include "../../common/utils/Logger.h"
#include "../../common/utils/Serializer.h"
#include "../routing/MessageRouter.h"
#include "../files/FileTransfer.h"
#include "../storage/Storage.h"
#include <chrono>

ClientHandler::ClientHandler(Socket* clientSocket) 
    : socket(clientSocket), handlerThread(nullptr), running(false),
      authManager(AuthManager::getInstance()), authenticated(false) {
}

ClientHandler::~ClientHandler() {
    stop();
    if (socket) {
        delete socket;
    }
}

void ClientHandler::start() {
    running = true;
    handlerThread = new std::thread(&ClientHandler::handleClient, this);
}

void ClientHandler::stop() {
    if (running) {
        running = false;
        
        // Cleanup
        if (authenticated && !username.empty()) {
            MessageRouter::getInstance().unregisterClient(username);
            Storage::getInstance().setUserOnline(username, false);
        }
        
        if (handlerThread && handlerThread->joinable()) {
            handlerThread->join();
            delete handlerThread;
            handlerThread = nullptr;
        }
    }
}

bool ClientHandler::sendPacket(const Packet& packet) {
    std::lock_guard<std::mutex> lock(sendMutex);
    
    try {
        std::vector<uint8_t> data = packet.serialize();
        ssize_t sent = socket->send(data);
        return sent == (ssize_t)data.size();
    } catch (const std::exception& e) {
        LOG_ERROR("Failed to send packet: " + std::string(e.what()));
        return false;
    }
}

Packet ClientHandler::receivePacket() {
    try {
        // First, receive the header (8 bytes)
        std::vector<uint8_t> header(PACKET_HEADER_SIZE);
        ssize_t received = socket->receive(header.data(), PACKET_HEADER_SIZE);
        
        if (received != PACKET_HEADER_SIZE) {
            throw std::runtime_error("Failed to receive complete header");
        }
        
        // Extract payload length
        uint32_t netLength;
        std::memcpy(&netLength, &header[4], sizeof(uint32_t));
        uint32_t payloadLength = ntohl(netLength);
        
        // Receive payload if present
        std::vector<uint8_t> fullPacket = header;
        if (payloadLength > 0) {
            std::vector<uint8_t> payload(payloadLength);
            received = socket->receive(payload.data(), payloadLength);
            
            if (received != (ssize_t)payloadLength) {
                throw std::runtime_error("Failed to receive complete payload");
            }
            
            fullPacket.insert(fullPacket.end(), payload.begin(), payload.end());
        }
        
        return Packet::deserialize(fullPacket);
    } catch (const std::exception& e) {
        LOG_ERROR("Failed to receive packet: " + std::string(e.what()));
        return Packet(PacketType::UNKNOWN);
    }
}

void ClientHandler::handleClient() {
    LOG_INFO("Client handler started for " + socket->getRemoteAddress());
    
    while (running && socket->connected()) {
        Packet packet = receivePacket();
        
        if (packet.getType() == PacketType::UNKNOWN) {
            LOG_WARNING("Received invalid packet, closing connection");
            break;
        }
        
        processPacket(packet);
    }
    
    LOG_INFO("Client handler stopped for " + socket->getRemoteAddress());
    running = false;
}

void ClientHandler::processPacket(const Packet& packet) {
    switch (packet.getType()) {
        case PacketType::SIGNUP_REQUEST:
            handleSignupRequest(packet);
            break;
            
        case PacketType::LOGIN_REQUEST:
            handleLoginRequest(packet);
            break;
            
        case PacketType::LOGOUT_REQUEST:
            handleLogoutRequest(packet);
            break;
            
        case PacketType::DM_REQUEST:
            handleDMRequest(packet);
            break;
            
        case PacketType::FILE_REQUEST:
            handleFileRequest(packet);
            break;
            
        case PacketType::FILE_CHUNK:
            handleFileChunk(packet);
            break;
            
        case PacketType::ONLINE_USERS_REQUEST:
            handleOnlineUsersRequest(packet);
            break;
            
        default:
            LOG_WARNING("Unhandled packet type: " + std::to_string(static_cast<int>(packet.getType())));
            Packet response = Packet::createResponse(
                PacketType::ERROR_RESPONSE,
                StatusCode::ERROR_INVALID_PACKET,
                "Unknown packet type"
            );
            sendPacket(response);
            break;
    }
}

void ClientHandler::handleSignupRequest(const Packet& packet) {
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() < 2) {
        Packet response = Packet::createResponse(
            PacketType::SIGNUP_RESPONSE,
            StatusCode::ERROR_INVALID_PACKET,
            "Invalid signup request format"
        );
        sendPacket(response);
        return;
    }
    
    std::string user = Serializer::trim(parts[0]);
    std::string pass = Serializer::trim(parts[1]);
    
    Packet response = authManager.handleSignup(user, pass);
    sendPacket(response);
}

void ClientHandler::handleLoginRequest(const Packet& packet) {
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() < 2) {
        Packet response = Packet::createResponse(
            PacketType::LOGIN_RESPONSE,
            StatusCode::ERROR_INVALID_PACKET,
            "Invalid login request format"
        );
        sendPacket(response);
        return;
    }
    
    std::string user = Serializer::trim(parts[0]);
    std::string pass = Serializer::trim(parts[1]);
    
    Packet response = authManager.handleLogin(user, pass);
    
    // Check if login was successful
    auto responseParts = Serializer::split(response.getPayloadAsString(), '|');
    if (!responseParts.empty()) {
        uint32_t status = std::stoul(responseParts[0]);
        if (status == static_cast<uint32_t>(StatusCode::SUCCESS)) {
            username = user;
            authenticated = true;
            MessageRouter::getInstance().registerClient(username, this);
            LOG_INFO("User authenticated: " + username);
        }
    }
    
    sendPacket(response);
}

void ClientHandler::handleLogoutRequest(const Packet& packet) {
    if (!authenticated) {
        Packet response = Packet::createResponse(
            PacketType::LOGOUT_RESPONSE,
            StatusCode::ERROR_NOT_LOGGED_IN,
            "Not logged in"
        );
        sendPacket(response);
        return;
    }
    
    Packet response = authManager.handleLogout(username);
    sendPacket(response);
    
    MessageRouter::getInstance().unregisterClient(username);
    authenticated = false;
    running = false;
}

void ClientHandler::handleDMRequest(const Packet& packet) {
    if (!authenticated) {
        Packet response = Packet::createResponse(
            PacketType::DM_RESPONSE,
            StatusCode::ERROR_NOT_LOGGED_IN,
            "You must be logged in to send messages"
        );
        sendPacket(response);
        return;
    }
    
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() < 2) {
        Packet response = Packet::createResponse(
            PacketType::DM_RESPONSE,
            StatusCode::ERROR_INVALID_PACKET,
            "Invalid message format"
        );
        sendPacket(response);
        return;
    }
    
    std::string recipient = Serializer::trim(parts[0]);
    std::string message = parts[1]; // Don't trim message, preserve formatting
    
    MessageRouter& router = MessageRouter::getInstance();
    bool success = router.routeDirectMessage(username, recipient, message);
    
    Packet response;
    if (success) {
        response = Packet::createResponse(
            PacketType::DM_RESPONSE,
            StatusCode::SUCCESS,
            "Message sent to " + recipient
        );
    } else {
        response = Packet::createResponse(
            PacketType::DM_RESPONSE,
            StatusCode::ERROR_USER_OFFLINE,
            "User " + recipient + " is not online"
        );
    }
    
    sendPacket(response);
}

void ClientHandler::handleFileRequest(const Packet& packet) {
    if (!authenticated) {
        Packet response = Packet::createResponse(
            PacketType::FILE_RESPONSE,
            StatusCode::ERROR_NOT_LOGGED_IN,
            "You must be logged in to transfer files"
        );
        sendPacket(response);
        return;
    }
    
    std::string payload = packet.getPayloadAsString();
    auto parts = Serializer::split(payload, '|');
    
    if (parts.size() < 3) {
        Packet response = Packet::createResponse(
            PacketType::FILE_RESPONSE,
            StatusCode::ERROR_INVALID_PACKET,
            "Invalid file transfer request"
        );
        sendPacket(response);
        return;
    }
    
    std::string recipient = Serializer::trim(parts[0]);
    std::string filename = Serializer::trim(parts[1]);
    uint64_t filesize = std::stoull(parts[2]);
    
    FileTransfer& ft = FileTransfer::getInstance();
    Packet response = ft.handleFileRequest(username, recipient, filename, filesize);
    sendPacket(response);
}

void ClientHandler::handleFileChunk(const Packet& packet) {
    // File chunk format: sessionId|chunkData
    // For simplicity, we'll handle this differently
    LOG_DEBUG("File chunk received");
}

void ClientHandler::handleOnlineUsersRequest(const Packet& packet) {
    if (!authenticated) {
        Packet response = Packet::createResponse(
            PacketType::ONLINE_USERS_RESPONSE,
            StatusCode::ERROR_NOT_LOGGED_IN,
            "You must be logged in"
        );
        sendPacket(response);
        return;
    }
    
    MessageRouter& router = MessageRouter::getInstance();
    Packet response = router.getOnlineUsersList();
    sendPacket(response);
}

std::string ClientHandler::getUsername() const {
    return username;
}

bool ClientHandler::isAuthenticated() const {
    return authenticated;
}

Socket* ClientHandler::getSocket() const {
    return socket;
}
