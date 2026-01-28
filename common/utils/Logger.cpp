#include "Logger.h"
#include <iomanip>

// Static member initialization
Logger* Logger::instance = nullptr;
std::mutex Logger::mutex;

Logger::Logger() : currentLevel(LogLevel::INFO), consoleOutput(true), fileOutput(false) {}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

Logger& Logger::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new Logger();
    }
    return *instance;
}

void Logger::setLogLevel(LogLevel level) {
    currentLevel = level;
}

void Logger::enableConsoleOutput(bool enable) {
    consoleOutput = enable;
}

void Logger::enableFileOutput(bool enable, const std::string& filepath) {
    fileOutput = enable;
    
    if (enable) {
        if (logFile.is_open()) {
            logFile.close();
        }
        
        logFilePath = filepath.empty() ? "app.log" : filepath;
        logFile.open(logFilePath, std::ios::app);
        
        if (!logFile.is_open()) {
            std::cerr << "Failed to open log file: " << logFilePath << std::endl;
            fileOutput = false;
        }
    } else {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
}

std::string Logger::getCurrentTime() {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::FATAL:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

void Logger::write(LogLevel level, const std::string& message) {
    if (level < currentLevel) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(mutex);
    
    std::string timestamp = getCurrentTime();
    std::string levelStr = levelToString(level);
    std::string logMessage = "[" + timestamp + "] [" + levelStr + "] " + message;
    
    if (consoleOutput) {
        if (level >= LogLevel::ERROR) {
            std::cerr << logMessage << std::endl;
        } else {
            std::cout << logMessage << std::endl;
        }
    }
    
    if (fileOutput && logFile.is_open()) {
        logFile << logMessage << std::endl;
        logFile.flush();
    }
}

void Logger::debug(const std::string& message) {
    write(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
    write(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
    write(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
    write(LogLevel::ERROR, message);
}

void Logger::fatal(const std::string& message) {
    write(LogLevel::FATAL, message);
}
