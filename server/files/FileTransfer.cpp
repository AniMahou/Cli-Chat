#include "FileTransfer.h"
#include "../../common/utils/Logger.h"
#include "../../common/utils/Serializer.h"
#include "../routing/MessageRouter.h"
#include "../core/ClientHandler.h"
#include <sys/stat.h>
#include <sstream>
#include <iomanip>

FileTransfer* FileTransfer::instance = nullptr;
std::mutex FileTransfer::mutex;

FileTransfer::FileTransfer() : transferDir("./server/storage/transfers") {}

FileTransfer::~FileTransfer() {}

FileTransfer& FileTransfer::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new FileTransfer();
    }
    return *instance;
}

bool FileTransfer::initialize(const std::string& transferDirectory) {
    transferDir = transferDirectory;
    
    // Create transfer directory if it doesn't exist
    struct stat st;
    if (stat(transferDir.c_str(), &st) != 0) {
        if (mkdir(transferDir.c_str(), 0755) != 0) {
            LOG_ERROR("Failed to create transfer directory: " + transferDir);
            return false;
        }
    }
    
    LOG_INFO("File transfer initialized with directory: " + transferDir);
    return true;
}

std::string FileTransfer::generateSessionId(const std::string& sender, const std::string& recipient) {
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::system_clock::to_time_t(now);
    
    std::ostringstream oss;
    oss << sender << "_" << recipient << "_" << timestamp;
    return oss.str();
}

Packet FileTransfer::handleFileRequest(const std::string& sender, const std::string& recipient, 
                                       const std::string& filename, uint64_t filesize) {
    LOG_INFO("File transfer request from " + sender + " to " + recipient + ": " + filename);
    
    // Check if recipient is online
    MessageRouter& router = MessageRouter::getInstance();
    if (!router.isClientOnline(recipient)) {
        LOG_WARNING("File transfer failed: recipient " + recipient + " is offline");
        return Packet::createResponse(
            PacketType::FILE_RESPONSE,
            StatusCode::ERROR_USER_OFFLINE,
            "Recipient is offline."
        );
    }
    
    // Create session
    std::string sessionId = generateSessionId(sender, recipient);
    FileTransferSession session;
    session.sender = sender;
    session.recipient = recipient;
    session.filename = filename;
    session.filesize = filesize;
    session.bytesTransferred = 0;
    session.buffer.reserve(filesize);
    
    std::lock_guard<std::mutex> lock(mutex);
    activeSessions[sessionId] = session;
    
    LOG_INFO("Created file transfer session: " + sessionId);
    
    // Notify recipient
    std::string notifyData = sender + "|" + filename + "|" + std::to_string(filesize) + "|" + sessionId;
    Packet notifyPacket(PacketType::FILE_NOTIFY, notifyData);
    
    ClientHandler* recipientHandler = router.getClientHandler(recipient);
    if (recipientHandler) {
        recipientHandler->sendPacket(notifyPacket);
    }
    
    // Return success to sender with session ID
    return Packet::createResponse(
        PacketType::FILE_RESPONSE,
        StatusCode::SUCCESS,
        "File transfer initiated|" + sessionId
    );
}

bool FileTransfer::handleFileChunk(const std::string& sessionId, const std::vector<uint8_t>& chunkData) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = activeSessions.find(sessionId);
    if (it == activeSessions.end()) {
        LOG_ERROR("File chunk received for unknown session: " + sessionId);
        return false;
    }
    
    FileTransferSession& session = it->second;
    
    // Append chunk to buffer
    session.buffer.insert(session.buffer.end(), chunkData.begin(), chunkData.end());
    session.bytesTransferred += chunkData.size();
    
    LOG_DEBUG("File chunk received for " + sessionId + ": " + 
              std::to_string(session.bytesTransferred) + "/" + std::to_string(session.filesize));
    
    // Check if transfer is complete
    if (session.bytesTransferred >= session.filesize) {
        return completeTransfer(sessionId);
    }
    
    return true;
}

bool FileTransfer::completeTransfer(const std::string& sessionId) {
    auto it = activeSessions.find(sessionId);
    if (it == activeSessions.end()) {
        return false;
    }
    
    FileTransferSession& session = it->second;
    
    // Save file
    std::string filepath = transferDir + "/" + session.recipient + "_" + session.filename;
    bool saved = Serializer::writeBinaryFile(filepath, session.buffer);
    
    if (saved) {
        LOG_INFO("File transfer completed: " + sessionId + " -> " + filepath);
        
        // Notify recipient
        MessageRouter& router = MessageRouter::getInstance();
        ClientHandler* recipientHandler = router.getClientHandler(session.recipient);
        
        if (recipientHandler) {
            std::string completeData = session.sender + "|" + session.filename + "|" + filepath;
            Packet completePacket(PacketType::FILE_COMPLETE, completeData);
            recipientHandler->sendPacket(completePacket);
        }
        
        // Clean up session
        activeSessions.erase(sessionId);
        return true;
    } else {
        LOG_ERROR("Failed to save transferred file: " + filepath);
        return false;
    }
}

void FileTransfer::cancelTransfer(const std::string& sessionId) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = activeSessions.find(sessionId);
    if (it != activeSessions.end()) {
        LOG_INFO("File transfer cancelled: " + sessionId);
        activeSessions.erase(it);
    }
}

bool FileTransfer::isSessionActive(const std::string& sessionId) {
    std::lock_guard<std::mutex> lock(mutex);
    return activeSessions.find(sessionId) != activeSessions.end();
}

FileTransferSession* FileTransfer::getSession(const std::string& sessionId) {
    std::lock_guard<std::mutex> lock(mutex);
    
    auto it = activeSessions.find(sessionId);
    if (it != activeSessions.end()) {
        return &(it->second);
    }
    return nullptr;
}
