#include "Socket.h"
#include "../../common/utils/Logger.h"
#include <fcntl.h>
#include <cstring>
#include <stdexcept>

Socket::Socket() : sockfd(-1), isConnected(false) {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        throw std::runtime_error("Failed to create socket");
    }
}

Socket::Socket(int fd) : sockfd(fd), isConnected(true) {
    // Get peer address
    socklen_t len = sizeof(address);
    getpeername(sockfd, (struct sockaddr*)&address, &len);
}

Socket::~Socket() {
    close();
}

void Socket::initAddress(int port) {
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
}

bool Socket::bind(int port) {
    initAddress(port);
    
    if (::bind(sockfd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        LOG_ERROR("Socket bind failed on port " + std::to_string(port));
        return false;
    }
    
    LOG_INFO("Socket bound to port " + std::to_string(port));
    return true;
}

bool Socket::listen(int backlog) {
    if (::listen(sockfd, backlog) < 0) {
        LOG_ERROR("Socket listen failed");
        return false;
    }
    
    LOG_INFO("Socket listening with backlog " + std::to_string(backlog));
    return true;
}

Socket* Socket::accept() {
    struct sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);
    
    int clientFd = ::accept(sockfd, (struct sockaddr*)&clientAddr, &clientLen);
    if (clientFd < 0) {
        return nullptr;
    }
    
    Socket* clientSocket = new Socket(clientFd);
    LOG_INFO("Accepted connection from " + clientSocket->getRemoteAddress());
    return clientSocket;
}

bool Socket::connect(const std::string& host, int port) {
    initAddress(port);
    
    // Convert host to IP
    if (inet_pton(AF_INET, host.c_str(), &address.sin_addr) <= 0) {
        LOG_ERROR("Invalid address: " + host);
        return false;
    }
    
    if (::connect(sockfd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        LOG_ERROR("Connection failed to " + host + ":" + std::to_string(port));
        return false;
    }
    
    isConnected = true;
    LOG_INFO("Connected to " + host + ":" + std::to_string(port));
    return true;
}

ssize_t Socket::send(const void* data, size_t length) {
    ssize_t totalSent = 0;
    ssize_t bytesLeft = length;
    ssize_t n;
    
    while (totalSent < (ssize_t)length) {
        n = ::send(sockfd, (char*)data + totalSent, bytesLeft, MSG_NOSIGNAL);
        if (n <= 0) {
            if (n < 0) {
                LOG_ERROR("Send failed: " + std::string(strerror(errno)));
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
        LOG_ERROR("Receive failed: " + std::string(strerror(errno)));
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

bool Socket::setReuseAddr(bool reuse) {
    int opt = reuse ? 1 : 0;
    return setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) >= 0;
}

void Socket::close() {
    if (sockfd >= 0) {
        ::close(sockfd);
        sockfd = -1;
        isConnected = false;
    }
}

int Socket::getFd() const {
    return sockfd;
}

bool Socket::connected() const {
    return isConnected && sockfd >= 0;
}

std::string Socket::getRemoteAddress() const {
    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &address.sin_addr, ip, INET_ADDRSTRLEN);
    return std::string(ip);
}

int Socket::getRemotePort() const {
    return ntohs(address.sin_port);
}
