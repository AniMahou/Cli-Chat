#include "Client.h"
#include "../cli/Display.h"
#include "../handlers/MessageHandler.h"
#include "../../common/utils/Serializer.h"
#include <iostream>
#include <chrono>
#include <arpa/inet.h>

Client::Client(const std::string& host, int port)
    : socket(nullptr), serverHost(host), serverPort(port),
      receiveThread(nullptr), running(false), connected(false), authenticated(false) {
}

Client::~Client() {
    disconnect();
}

bool Client::connectToServer() {
    try {
        socket = new Socket();
        
        Display::showInfo("Connecting to server at " + serverHost + ":" + std::to_string(serverPort) + "...");
        
        if (!socket->connect(serverHost, serverPort)) {
            Display::showError("Failed to connect to server");
            delete socket;
            socket = nullptr;
            return false;
        }
        
        connected = true;
        running = true;
        
        // Start receive thread
        receiveThread = new std::thread(&Client::receiveMessages, this);
        
        Display::showSuccess("Connected to server!");
        return true;
        
    } catch (const std::exception& e) {
        Display::showError("Connection error: " + std::string(e.what()));
        return false;
    }
}

void Client::disconnect() {
    if (running) {
        running = false;
        
        if (receiveThread && receiveThread->joinable()) {
            receiveThread->join();
            delete receiveThread;
            receiveThread = nullptr;
        }
        
        if (socket) {
            socket->disconnect();
            delete socket;
            socket = nullptr;
        }
        
        connected = false;
        authenticated = false;
    }
}

bool Client::sendPacket(const Packet& packet) {
    std::lock_guard<std::mutex> lock(sendMutex);
    
    try {
        std::vector<uint8_t> data = packet.serialize();
        ssize_t sent = socket->send(data);
        return sent == (ssize_t)data.size();
    } catch (const std::exception& e) {
        Display::showError("Failed to send packet: " + std::string(e.what()));
        return false;
    }
}

Packet Client::receivePacket() {
    try {
        // Receive header first (8 bytes)
        std::vector<uint8_t> header(PACKET_HEADER_SIZE);
        ssize_t received = socket->receive(header.data(), PACKET_HEADER_SIZE);
        
        if (received != PACKET_HEADER_SIZE) {
            throw std::runtime_error("Failed to receive complete header");
        }
        
        // Extract payload length
        uint32_t netLength;
        std::memcpy(&netLength, &header[4], sizeof(uint32_t));
        uint32_t payloadLength = ntohl(netLength);
        
        // Receive payload if present
        std::vector<uint8_t> fullPacket = header;
        if (payloadLength > 0) {
            std::vector<uint8_t> payload(payloadLength);
            received = socket->receive(payload.data(), payloadLength);
            
            if (received != (ssize_t)payloadLength) {
                throw std::runtime_error("Failed to receive complete payload");
            }
            
            fullPacket.insert(fullPacket.end(), payload.begin(), payload.end());
        }
        
        return Packet::deserialize(fullPacket);
    } catch (const std::exception& e) {
        return Packet(PacketType::UNKNOWN);
    }
}

void Client::receiveMessages() {
    while (running && socket->connected()) {
        Packet packet = receivePacket();
        
        if (packet.getType() == PacketType::UNKNOWN) {
            if (running) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            continue;
        }
        
        MessageHandler::handleIncomingMessage(packet);
    }
}

void Client::run() {
    Display::showWelcome();
    Display::showHelp();
    Display::newLine();
    
    std::string input;
    
    while (true) {
        Display::showPrompt(authenticated ? currentUsername : "");
        
        std::getline(std::cin, input);
        
        if (std::cin.eof() || !running) {
            break;
        }
        
        if (input.empty()) {
            continue;
        }
        
        Command command = CommandParser::parse(input);
        
        if (command.type == CommandType::UNKNOWN) {
            Display::showError("Unknown command. Type /help for available commands.");
            continue;
        }
        
        processCommand(command);
        
        if (command.type == CommandType::QUIT) {
            break;
        }
    }
}

void Client::processCommand(const Command& command) {
    switch (command.type) {
        case CommandType::SIGNUP:
            handleSignup(command);
            break;
            
        case CommandType::LOGIN:
            handleLogin(command);
            break;
            
        case CommandType::LOGOUT:
            handleLogout(command);
            break;
            
        case CommandType::DM:
            handleDM(command);
            break;
            
        case CommandType::SENDFILE:
            handleSendFile(command);
            break;
            
        case CommandType::ONLINE:
            handleOnlineUsers(command);
            break;
            
        case CommandType::HELP:
            handleHelp(command);
            break;
            
        case CommandType::QUIT:
            handleQuit(command);
            break;
            
        default:
            Display::showError("Command not implemented");
            break;
    }
}

void Client::handleSignup(const Command& command) {
    if (!connected) {
        Display::showError("Not connected to server");
        return;
    }
    
    if (command.args.size() < 2) {
        Display::showError("Usage: /signup <username> <password>");
        return;
    }
    
    std::string username = command.args[0];
    std::string password = command.args[1];
    
    Packet packet = Packet::createSignupRequest(username, password);
    sendPacket(packet);
}

void Client::handleLogin(const Command& command) {
    if (!connected) {
        Display::showError("Not connected to server");
        return;
    }
    
    if (authenticated) {
        Display::showError("Already logged in as " + currentUsername);
        return;
    }
    
    if (command.args.size() < 2) {
        Display::showError("Usage: /login <username> <password>");
        return;
    }
    
    std::string username = command.args[0];
    std::string password = command.args[1];
    
    Packet packet = Packet::createLoginRequest(username, password);
    
    if (sendPacket(packet)) {
        // Wait a bit for response
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        // We'll set authenticated flag when we receive success response
        // For now, assume login attempt was made
        currentUsername = username;
        authenticated = true; // This will be verified by the response
    }
}

void Client::handleLogout(const Command& command) {
    if (!connected) {
        Display::showError("Not connected to server");
        return;
    }
    
    if (!authenticated) {
        Display::showError("Not logged in");
        return;
    }
    
    Packet packet = Packet::createLogoutRequest();
    sendPacket(packet);
    
    authenticated = false;
    currentUsername.clear();
}

void Client::handleDM(const Command& command) {
    if (!connected) {
        Display::showError("Not connected to server");
        return;
    }
    
    if (!authenticated) {
        Display::showError("You must be logged in to send messages");
        return;
    }
    
    if (command.args.size() < 2) {
        Display::showError("Usage: /dm <username> <message>");
        return;
    }
    
    std::string recipient = command.args[0];
    std::string message = command.args[1];
    
    Packet packet = Packet::createDMRequest(recipient, message);
    sendPacket(packet);
}

void Client::handleSendFile(const Command& command) {
    if (!connected) {
        Display::showError("Not connected to server");
        return;
    }
    
    if (!authenticated) {
        Display::showError("You must be logged in to send files");
        return;
    }
    
    if (command.args.size() < 2) {
        Display::showError("Usage: /sendfile <username> <filepath>");
        return;
    }
    
    std::string recipient = command.args[0];
    std::string filepath = command.args[1];
    
    // Check if file exists
    if (!Serializer::fileExists(filepath)) {
        Display::showError("File not found: " + filepath);
        return;
    }
    
    // Get file info
    std::string filename = Serializer::getFilename(filepath);
    uint64_t filesize = Serializer::getFileSize(filepath);
    
    Display::showInfo("Preparing to send: " + filename + " (" + std::to_string(filesize) + " bytes)");
    
    // Send file request
    Packet requestPacket = Packet::createFileRequest(recipient, filename, filesize);
    
    if (!sendPacket(requestPacket)) {
        Display::showError("Failed to send file request");
        return;
    }
    
    Display::showInfo("File transfer request sent. Waiting for server response...");
    
    // Read file data
    std::vector<uint8_t> fileData = Serializer::readBinaryFile(filepath);
    
    if (fileData.empty()) {
        Display::showError("Failed to read file");
        return;
    }
    
    // Send file in chunks
    size_t offset = 0;
    int chunkCount = 0;
    
    while (offset < fileData.size()) {
        size_t chunkSize = std::min(FILE_CHUNK_SIZE, fileData.size() - offset);
        std::vector<uint8_t> chunk(fileData.begin() + offset, fileData.begin() + offset + chunkSize);
        
        Packet chunkPacket(PacketType::FILE_CHUNK, chunk);
        
        if (!sendPacket(chunkPacket)) {
            Display::showError("Failed to send file chunk");
            return;
        }
        
        offset += chunkSize;
        chunkCount++;
        
        // Show progress
        int progress = (offset * 100) / fileData.size();
        if (chunkCount % 10 == 0 || offset >= fileData.size()) {
            Display::showInfo("Sending... " + std::to_string(progress) + "%");
        }
    }
    
    Display::showSuccess("File sent successfully!");
}

void Client::handleOnlineUsers(const Command& command) {
    if (!connected) {
        Display::showError("Not connected to server");
        return;
    }
    
    if (!authenticated) {
        Display::showError("You must be logged in to view online users");
        return;
    }
    
    Packet packet = Packet::createOnlineUsersRequest();
    sendPacket(packet);
}

void Client::handleHelp(const Command& command) {
    Display::showHelp();
}

void Client::handleQuit(const Command& command) {
    if (authenticated) {
        Packet packet = Packet::createLogoutRequest();
        sendPacket(packet);
    }
    
    Display::showInfo("Disconnecting...");
    disconnect();
    Display::showInfo("Goodbye!");
}

bool Client::isConnected() const {
    return connected;
}

bool Client::isAuthenticated() const {
    return authenticated;
}

std::string Client::getUsername() const {
    return currentUsername;
}
