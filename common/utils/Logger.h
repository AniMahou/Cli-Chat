#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <iostream>
#include <sstream>
#include <ctime>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL
};

class Logger {
private:
    static Logger* instance;
    static std::mutex mutex;
    
    LogLevel currentLevel;
    bool consoleOutput;
    bool fileOutput;
    std::ofstream logFile;
    std::string logFilePath;
    
    Logger();
    ~Logger();
    
    std::string getCurrentTime();
    std::string levelToString(LogLevel level);
    void write(LogLevel level, const std::string& message);
    
public:
    // Singleton access
    static Logger& getInstance();
    
    // Configuration
    void setLogLevel(LogLevel level);
    void enableConsoleOutput(bool enable);
    void enableFileOutput(bool enable, const std::string& filepath = "");
    
    // Logging methods
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    void fatal(const std::string& message);
    
    // Template method for formatted logging
    template<typename... Args>
    void log(LogLevel level, Args... args) {
        std::ostringstream oss;
        (oss << ... << args);
        write(level, oss.str());
    }
    
    // Delete copy constructor and assignment operator
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};

// Convenience macros
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg)
#define LOG_INFO(msg) Logger::getInstance().info(msg)
#define LOG_WARNING(msg) Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) Logger::getInstance().error(msg)
#define LOG_FATAL(msg) Logger::getInstance().fatal(msg)

#endif // LOGGER_H
