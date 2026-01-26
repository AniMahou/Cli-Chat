#include "Socket.h"
#include <unistd.h>

Socket::Socket(int fd) : fd(fd) {}

int Socket::getFd() const {
    return fd;
}

bool Socket::sendBytes(const std::vector<char>& data) {
    uint32_t len = htonl(data.size());

    if (write(fd, &len, sizeof(len)) != sizeof(len))
        return false;

    size_t sent = 0;
    while (sent < data.size()) {
        ssize_t n = write(fd, data.data() + sent, data.size() - sent);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}


std::vector<char> Socket::receiveBytes() {
    uint32_t len_net;
    ssize_t n = read(fd, &len_net, sizeof(len_net));
    if (n <= 0) return {};

    uint32_t len = ntohl(len_net);
    std::vector<char> buffer(len);

    size_t received = 0;
    while (received < len) {
        n = read(fd, buffer.data() + received, len - received);
        if (n <= 0) return {};
        received += n;
    }

    return buffer;
}

