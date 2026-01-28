#include "Packet.h"
#include <cstring>
#include <stdexcept>
#include <arpa/inet.h>

// Constructors
Packet::Packet() : header(PacketType::UNKNOWN, 0) {}

Packet::Packet(PacketType type) : header(type, 0) {}

Packet::Packet(PacketType type, const std::string& data) : header(type, data.length()) {
    payload.assign(data.begin(), data.end());
}

Packet::Packet(PacketType type, const std::vector<uint8_t>& data) : header(type, data.size()) {
    payload = data;
}

// Getters
PacketType Packet::getType() const {
    return static_cast<PacketType>(header.type);
}

uint32_t Packet::getPayloadLength() const {
    return header.payloadLength;
}

const std::vector<uint8_t>& Packet::getPayload() const {
    return payload;
}

std::string Packet::getPayloadAsString() const {
    return std::string(payload.begin(), payload.end());
}

// Setters
void Packet::setType(PacketType type) {
    header.type = static_cast<uint32_t>(type);
}

void Packet::setPayload(const std::string& data) {
    payload.assign(data.begin(), data.end());
    header.payloadLength = payload.size();
}

void Packet::setPayload(const std::vector<uint8_t>& data) {
    payload = data;
    header.payloadLength = payload.size();
}

void Packet::appendPayload(const std::vector<uint8_t>& data) {
    payload.insert(payload.end(), data.begin(), data.end());
    header.payloadLength = payload.size();
}

// Serialization
std::vector<uint8_t> Packet::serialize() const {
    std::vector<uint8_t> result;
    result.reserve(PACKET_HEADER_SIZE + payload.size());
    
    // Convert to network byte order
    uint32_t netType = htonl(header.type);
    uint32_t netLength = htonl(header.payloadLength);
    
    // Append header
    const uint8_t* typeBytes = reinterpret_cast<const uint8_t*>(&netType);
    result.insert(result.end(), typeBytes, typeBytes + sizeof(uint32_t));
    
    const uint8_t* lengthBytes = reinterpret_cast<const uint8_t*>(&netLength);
    result.insert(result.end(), lengthBytes, lengthBytes + sizeof(uint32_t));
    
    // Append payload
    result.insert(result.end(), payload.begin(), payload.end());
    
    return result;
}

Packet Packet::deserialize(const std::vector<uint8_t>& data) {
    if (data.size() < PACKET_HEADER_SIZE) {
        throw std::runtime_error("Invalid packet: too small");
    }
    
    // Extract header
    uint32_t netType, netLength;
    std::memcpy(&netType, &data[0], sizeof(uint32_t));
    std::memcpy(&netLength, &data[4], sizeof(uint32_t));
    
    // Convert from network byte order
    uint32_t type = ntohl(netType);
    uint32_t length = ntohl(netLength);
    
    // Validate
    if (data.size() < PACKET_HEADER_SIZE + length) {
        throw std::runtime_error("Invalid packet: payload size mismatch");
    }
    
    if (length > MAX_PACKET_SIZE) {
        throw std::runtime_error("Invalid packet: payload too large");
    }
    
    // Create packet
    Packet packet(static_cast<PacketType>(type));
    
    if (length > 0) {
        std::vector<uint8_t> payloadData(data.begin() + PACKET_HEADER_SIZE, 
                                         data.begin() + PACKET_HEADER_SIZE + length);
        packet.setPayload(payloadData);
    }
    
    return packet;
}

// Utility
void Packet::clear() {
    header.type = static_cast<uint32_t>(PacketType::UNKNOWN);
    header.payloadLength = 0;
    payload.clear();
}

bool Packet::isValid() const {
    return header.type != static_cast<uint32_t>(PacketType::UNKNOWN) &&
           header.payloadLength == payload.size() &&
           payload.size() <= MAX_PACKET_SIZE;
}

// Helper methods
Packet Packet::createSignupRequest(const std::string& username, const std::string& password) {
    std::string data = username + "|" + password;
    return Packet(PacketType::SIGNUP_REQUEST, data);
}

Packet Packet::createLoginRequest(const std::string& username, const std::string& password) {
    std::string data = username + "|" + password;
    return Packet(PacketType::LOGIN_REQUEST, data);
}

Packet Packet::createDMRequest(const std::string& recipient, const std::string& message) {
    std::string data = recipient + "|" + message;
    return Packet(PacketType::DM_REQUEST, data);
}

Packet Packet::createFileRequest(const std::string& recipient, const std::string& filename, uint64_t filesize) {
    std::string data = recipient + "|" + filename + "|" + std::to_string(filesize);
    return Packet(PacketType::FILE_REQUEST, data);
}

Packet Packet::createResponse(PacketType responseType, StatusCode status, const std::string& message) {
    std::string data = std::to_string(static_cast<uint32_t>(status));
    if (!message.empty()) {
        data += "|" + message;
    }
    return Packet(responseType, data);
}

Packet Packet::createOnlineUsersRequest() {
    return Packet(PacketType::ONLINE_USERS_REQUEST);
}

Packet Packet::createLogoutRequest() {
    return Packet(PacketType::LOGOUT_REQUEST);
}
