#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <string>
#include <vector>
#include <sstream>
#include <cstdint>

class Serializer {
public:
    // String utilities
    static std::vector<std::string> split(const std::string& str, char delimiter);
    static std::string join(const std::vector<std::string>& tokens, const std::string& delimiter);
    static std::string trim(const std::string& str);
    
    // Encoding/Decoding
    static std::string base64Encode(const std::vector<uint8_t>& data);
    static std::vector<uint8_t> base64Decode(const std::string& encoded);
    
    // Integer serialization (network byte order)
    static std::vector<uint8_t> serializeUint32(uint32_t value);
    static uint32_t deserializeUint32(const std::vector<uint8_t>& data, size_t offset = 0);
    static std::vector<uint8_t> serializeUint64(uint64_t value);
    static uint64_t deserializeUint64(const std::vector<uint8_t>& data, size_t offset = 0);
    
    // File utilities
    static std::vector<uint8_t> readBinaryFile(const std::string& filepath);
    static bool writeBinaryFile(const std::string& filepath, const std::vector<uint8_t>& data);
    static std::string getFilename(const std::string& path);
    static uint64_t getFileSize(const std::string& filepath);
    static bool fileExists(const std::string& filepath);
    
private:
    static const std::string base64Chars;
};

#endif // SERIALIZER_H
