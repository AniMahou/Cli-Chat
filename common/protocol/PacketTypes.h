#ifndef PACKET_TYPES_H
#define PACKET_TYPES_H

#include <cstdint>

// Packet type enumeration
enum class PacketType : uint32_t {
    // Authentication packets
    SIGNUP_REQUEST = 1,
    SIGNUP_RESPONSE = 2,
    LOGIN_REQUEST = 3,
    LOGIN_RESPONSE = 4,
    LOGOUT_REQUEST = 5,
    LOGOUT_RESPONSE = 6,
    
    // Messaging packets
    DM_REQUEST = 10,
    DM_RESPONSE = 11,
    DM_NOTIFY = 12,
    
    // File transfer packets
    FILE_REQUEST = 20,
    FILE_RESPONSE = 21,
    FILE_CHUNK = 22,
    FILE_ACK = 23,
    FILE_COMPLETE = 24,
    FILE_NOTIFY = 25,
    
    // User management packets
    ONLINE_USERS_REQUEST = 30,
    ONLINE_USERS_RESPONSE = 31,
    
    // Status packets
    ERROR_RESPONSE = 100,
    SUCCESS_RESPONSE = 101,
    HEARTBEAT = 102,
    
    UNKNOWN = 999
};

// Status codes
enum class StatusCode : uint32_t {
    SUCCESS = 0,
    ERROR_AUTH_FAILED = 1,
    ERROR_USER_EXISTS = 2,
    ERROR_USER_NOT_FOUND = 3,
    ERROR_USER_OFFLINE = 4,
    ERROR_INVALID_PACKET = 5,
    ERROR_FILE_NOT_FOUND = 6,
    ERROR_FILE_TRANSFER_FAILED = 7,
    ERROR_PERMISSION_DENIED = 8,
    ERROR_INTERNAL = 9,
    ERROR_ALREADY_LOGGED_IN = 10,
    ERROR_NOT_LOGGED_IN = 11
};

#endif // PACKET_TYPES_H
