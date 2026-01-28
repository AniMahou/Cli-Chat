#ifndef SERVER_SOCKET_H
#define SERVER_SOCKET_H

#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>

class Socket {
private:
    int sockfd;
    struct sockaddr_in address;
    bool isConnected;
    
public:
    Socket();
    Socket(int fd);
    ~Socket();
    
    // Server operations
    bool bind(int port);
    bool listen(int backlog = 10);
    Socket* accept();
    
    // Client operations
    bool connect(const std::string& host, int port);
    
    // I/O operations
    ssize_t send(const void* data, size_t length);
    ssize_t send(const std::vector<uint8_t>& data);
    ssize_t receive(void* buffer, size_t length);
    ssize_t receive(std::vector<uint8_t>& buffer, size_t maxLength);
    
    // Control
    bool setNonBlocking(bool nonBlocking);
    bool setReuseAddr(bool reuse);
    void close();
    
    // Getters
    int getFd() const;
    bool connected() const;
    std::string getRemoteAddress() const;
    int getRemotePort() const;
    
private:
    void initAddress(int port);
};

#endif // SERVER_SOCKET_H
