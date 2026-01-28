#ifndef CLIENT_SOCKET_H
#define CLIENT_SOCKET_H

#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>

class Socket {
private:
    int sockfd;
    struct sockaddr_in serverAddress;
    bool isConnected;
    
public:
    Socket();
    ~Socket();
    
    // Connection
    bool connect(const std::string& host, int port);
    void disconnect();
    
    // I/O operations
    ssize_t send(const void* data, size_t length);
    ssize_t send(const std::vector<uint8_t>& data);
    ssize_t receive(void* buffer, size_t length);
    ssize_t receive(std::vector<uint8_t>& buffer, size_t maxLength);
    
    // Control
    bool setNonBlocking(bool nonBlocking);
    
    // Status
    bool connected() const;
    int getFd() const;
};

#endif // CLIENT_SOCKET_H
