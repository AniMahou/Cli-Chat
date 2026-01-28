#ifndef FILE_TRANSFER_H
#define FILE_TRANSFER_H

#include "../../common/protocol/Packet.h"
#include <string>
#include <map>
#include <mutex>

// Forward declaration
class ClientHandler;

struct FileTransferSession {
    std::string sender;
    std::string recipient;
    std::string filename;
    uint64_t filesize;
    uint64_t bytesTransferred;
    std::vector<uint8_t> buffer;
    
    FileTransferSession() : filesize(0), bytesTransferred(0) {}
};

class FileTransfer {
private:
    static FileTransfer* instance;
    static std::mutex mutex;
    
    std::map<std::string, FileTransferSession> activeSessions; // key: sessionId
    std::string transferDir;
    
    FileTransfer();
    ~FileTransfer();
    
    std::string generateSessionId(const std::string& sender, const std::string& recipient);
    
public:
    static FileTransfer& getInstance();
    
    // Initialization
    bool initialize(const std::string& transferDirectory);
    
    // File transfer operations
    Packet handleFileRequest(const std::string& sender, const std::string& recipient, 
                            const std::string& filename, uint64_t filesize);
    bool handleFileChunk(const std::string& sessionId, const std::vector<uint8_t>& chunkData);
    bool completeTransfer(const std::string& sessionId);
    void cancelTransfer(const std::string& sessionId);
    
    // Query
    bool isSessionActive(const std::string& sessionId);
    FileTransferSession* getSession(const std::string& sessionId);
    
    // Delete copy constructor and assignment operator
    FileTransfer(const FileTransfer&) = delete;
    FileTransfer& operator=(const FileTransfer&) = delete;
};

#endif // FILE_TRANSFER_H
