#ifndef PACKET_H
#define PACKET_H

#include "PacketTypes.h"
#include <string>
#include <vector>
#include <cstring>

// Packet header structure (fixed size)
struct PacketHeader {
    uint32_t type;          // Packet type (from PacketType enum)
    uint32_t payloadLength; // Length of payload in bytes
    
    PacketHeader() : type(0), payloadLength(0) {}
    PacketHeader(PacketType t, uint32_t len) 
        : type(static_cast<uint32_t>(t)), payloadLength(len) {}
};

// Main packet class
class Packet {
private:
    PacketHeader header;
    std::vector<uint8_t> payload;
    
public:
    // Constructors
    Packet();
    Packet(PacketType type);
    Packet(PacketType type, const std::string& data);
    Packet(PacketType type, const std::vector<uint8_t>& data);
    
    // Getters
    PacketType getType() const;
    uint32_t getPayloadLength() const;
    const std::vector<uint8_t>& getPayload() const;
    std::string getPayloadAsString() const;
    
    // Setters
    void setType(PacketType type);
    void setPayload(const std::string& data);
    void setPayload(const std::vector<uint8_t>& data);
    void appendPayload(const std::vector<uint8_t>& data);
    
    // Serialization
    std::vector<uint8_t> serialize() const;
    static Packet deserialize(const std::vector<uint8_t>& data);
    
    // Utility
    void clear();
    bool isValid() const;
    
    // Helper methods for creating specific packet types
    static Packet createSignupRequest(const std::string& username, const std::string& password);
    static Packet createLoginRequest(const std::string& username, const std::string& password);
    static Packet createDMRequest(const std::string& recipient, const std::string& message);
    static Packet createFileRequest(const std::string& recipient, const std::string& filename, uint64_t filesize);
    static Packet createResponse(PacketType responseType, StatusCode status, const std::string& message = "");
    static Packet createOnlineUsersRequest();
    static Packet createLogoutRequest();
};

// Constants
const size_t PACKET_HEADER_SIZE = sizeof(uint32_t) * 2; // 8 bytes
const size_t MAX_PACKET_SIZE = 1024 * 1024 * 10; // 10 MB max packet size
const size_t FILE_CHUNK_SIZE = 4096; // 4 KB chunks for file transfer

#endif // PACKET_H
