#include "ClientHandler.h"
#include "../network/Socket.h"
#include "../../common/utils/Logger.h"
#include "../../common/utils/Serializer.h"

ClientHandler::ClientHandler(int clientSocket, MessageRouter* router)
    : clientSocket(clientSocket), router(router) {}

void ClientHandler::handle() {
    Socket socket(clientSocket);

    while (true) {
        auto data = socket.receiveBytes();
        if (data.empty()) break;

        Packet packet = Serializer::deserialize(data);
        Logger::info("Packet received: type=" + std::to_string((int)packet.type));

        switch (packet.type) {

            case PacketType::LOGIN:
                username = packet.sender;
                router->registerClient(username, clientSocket);
                Logger::info("DEBUG: User '" + username + "' registered with FD " + std::to_string(clientSocket));
                break;
        

        case PacketType::DIRECT_MESSAGE:
            Logger::info("DM from " + username + " to " + packet.recipient);
            router->routeDirect(packet.recipient, data);
            break;

        default:
            Logger::info("Unhandled packet type");
        }
    }

    if (!username.empty()) {
        router->unregisterClient(username);
    }
}
