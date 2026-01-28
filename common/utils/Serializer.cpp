#include "Serializer.h"
#include <fstream>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <arpa/inet.h>
#include <sys/stat.h>

const std::string Serializer::base64Chars = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

// String utilities
std::vector<std::string> Serializer::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    
    return tokens;
}

std::string Serializer::join(const std::vector<std::string>& tokens, const std::string& delimiter) {
    std::string result;
    for (size_t i = 0; i < tokens.size(); ++i) {
        result += tokens[i];
        if (i < tokens.size() - 1) {
            result += delimiter;
        }
    }
    return result;
}

std::string Serializer::trim(const std::string& str) {
    auto start = std::find_if_not(str.begin(), str.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    auto end = std::find_if_not(str.rbegin(), str.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();
    
    return (start < end) ? std::string(start, end) : std::string();
}

// Base64 encoding
std::string Serializer::base64Encode(const std::vector<uint8_t>& data) {
    std::string encoded;
    int val = 0;
    int valb = -6;
    
    for (uint8_t c : data) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            encoded.push_back(base64Chars[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    
    if (valb > -6) {
        encoded.push_back(base64Chars[((val << 8) >> (valb + 8)) & 0x3F]);
    }
    
    while (encoded.size() % 4) {
        encoded.push_back('=');
    }
    
    return encoded;
}

std::vector<uint8_t> Serializer::base64Decode(const std::string& encoded) {
    std::vector<uint8_t> decoded;
    std::vector<int> T(256, -1);
    
    for (int i = 0; i < 64; i++) {
        T[base64Chars[i]] = i;
    }
    
    int val = 0;
    int valb = -8;
    
    for (unsigned char c : encoded) {
        if (T[c] == -1) break;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) {
            decoded.push_back((val >> valb) & 0xFF);
            valb -= 8;
        }
    }
    
    return decoded;
}

// Integer serialization
std::vector<uint8_t> Serializer::serializeUint32(uint32_t value) {
    uint32_t netValue = htonl(value);
    std::vector<uint8_t> result(4);
    std::memcpy(result.data(), &netValue, 4);
    return result;
}

uint32_t Serializer::deserializeUint32(const std::vector<uint8_t>& data, size_t offset) {
    if (data.size() < offset + 4) {
        return 0;
    }
    uint32_t netValue;
    std::memcpy(&netValue, &data[offset], 4);
    return ntohl(netValue);
}

std::vector<uint8_t> Serializer::serializeUint64(uint64_t value) {
    // Convert to network byte order (big-endian)
    std::vector<uint8_t> result(8);
    for (int i = 7; i >= 0; --i) {
        result[i] = value & 0xFF;
        value >>= 8;
    }
    return result;
}

uint64_t Serializer::deserializeUint64(const std::vector<uint8_t>& data, size_t offset) {
    if (data.size() < offset + 8) {
        return 0;
    }
    uint64_t result = 0;
    for (size_t i = 0; i < 8; ++i) {
        result = (result << 8) | data[offset + i];
    }
    return result;
}

// File utilities
std::vector<uint8_t> Serializer::readBinaryFile(const std::string& filepath) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file) {
        return std::vector<uint8_t>();
    }
    
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> buffer(size);
    file.read(reinterpret_cast<char*>(buffer.data()), size);
    file.close();
    
    return buffer;
}

bool Serializer::writeBinaryFile(const std::string& filepath, const std::vector<uint8_t>& data) {
    std::ofstream file(filepath, std::ios::binary);
    if (!file) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(data.data()), data.size());
    file.close();
    
    return true;
}

std::string Serializer::getFilename(const std::string& path) {
    size_t pos = path.find_last_of("/\\");
    if (pos == std::string::npos) {
        return path;
    }
    return path.substr(pos + 1);
}

uint64_t Serializer::getFileSize(const std::string& filepath) {
    struct stat stat_buf;
    int rc = stat(filepath.c_str(), &stat_buf);
    return rc == 0 ? stat_buf.st_size : 0;
}

bool Serializer::fileExists(const std::string& filepath) {
    struct stat buffer;
    return (stat(filepath.c_str(), &buffer) == 0);
}
