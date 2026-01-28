#include "Socket.h"
#include <fcntl.h>
#include <cstring>
#include <stdexcept>
#include <iostream>

Socket::Socket() : sockfd(-1), isConnected(false) {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        throw std::runtime_error("Failed to create socket");
    }
}

Socket::~Socket() {
    disconnect();
}

bool Socket::connect(const std::string& host, int port) {
    std::memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    
    // Convert host to IP
    if (inet_pton(AF_INET, host.c_str(), &serverAddress.sin_addr) <= 0) {
        std::cerr << "Invalid address: " << host << std::endl;
        return false;
    }
    
    if (::connect(sockfd, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Connection failed to " << host << ":" << port << std::endl;
        return false;
    }
    
    isConnected = true;
    return true;
}

void Socket::disconnect() {
    if (sockfd >= 0) {
        ::close(sockfd);
        sockfd = -1;
        isConnected = false;
    }
}

ssize_t Socket::send(const void* data, size_t length) {
    ssize_t totalSent = 0;
    ssize_t bytesLeft = length;
    ssize_t n;
    
    while (totalSent < (ssize_t)length) {
        n = ::send(sockfd, (char*)data + totalSent, bytesLeft, MSG_NOSIGNAL);
        if (n <= 0) {
            if (n < 0) {
                std::cerr << "Send failed: " << strerror(errno) << std::endl;
            }
            return n;
        }
        totalSent += n;
        bytesLeft -= n;
    }
    
    return totalSent;
}

ssize_t Socket::send(const std::vector<uint8_t>& data) {
    return send(data.data(), data.size());
}

ssize_t Socket::receive(void* buffer, size_t length) {
    ssize_t n = recv(sockfd, buffer, length, 0);
    if (n < 0) {
        std::cerr << "Receive failed: " << strerror(errno) << std::endl;
    } else if (n == 0) {
        isConnected = false;
    }
    return n;
}

ssize_t Socket::receive(std::vector<uint8_t>& buffer, size_t maxLength) {
    buffer.resize(maxLength);
    ssize_t n = receive(buffer.data(), maxLength);
    if (n > 0) {
        buffer.resize(n);
    } else {
        buffer.clear();
    }
    return n;
}

bool Socket::setNonBlocking(bool nonBlocking) {
    int flags = fcntl(sockfd, F_GETFL, 0);
    if (flags < 0) {
        return false;
    }
    
    if (nonBlocking) {
        flags |= O_NONBLOCK;
    } else {
        flags &= ~O_NONBLOCK;
    }
    
    return fcntl(sockfd, F_SETFL, flags) >= 0;
}

bool Socket::connected() const {
    return isConnected && sockfd >= 0;
}

int Socket::getFd() const {
    return sockfd;
}
