#ifndef MESSAGE_HANDLER_H
#define MESSAGE_HANDLER_H

#include "../../common/protocol/Packet.h"
#include <string>

class MessageHandler {
public:
    static void handleIncomingMessage(const Packet& packet);
    static void handleDMNotification(const Packet& packet);
    static void handleFileNotification(const Packet& packet);
    static void handleFileComplete(const Packet& packet);
    static void handleResponse(const Packet& packet, const std::string& context = "");
};

#endif // MESSAGE_HANDLER_H
