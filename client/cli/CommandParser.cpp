#include "CommandParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>

std::string CommandParser::trim(const std::string& str) {
    auto start = std::find_if_not(str.begin(), str.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    auto end = std::find_if_not(str.rbegin(), str.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();
    
    return (start < end) ? std::string(start, end) : std::string();
}

std::vector<std::string> CommandParser::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;
    
    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];
        
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (std::isspace(c) && !inQuotes) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += c;
        }
    }
    
    if (!token.empty()) {
        tokens.push_back(token);
    }
    
    return tokens;
}

CommandType CommandParser::getCommandType(const std::string& cmd) {
    std::string cmdLower = cmd;
    std::transform(cmdLower.begin(), cmdLower.end(), cmdLower.begin(), ::tolower);
    
    if (cmdLower == "/signup") return CommandType::SIGNUP;
    if (cmdLower == "/login") return CommandType::LOGIN;
    if (cmdLower == "/logout") return CommandType::LOGOUT;
    if (cmdLower == "/dm") return CommandType::DM;
    if (cmdLower == "/sendfile") return CommandType::SENDFILE;
    if (cmdLower == "/online") return CommandType::ONLINE;
    if (cmdLower == "/help") return CommandType::HELP;
    if (cmdLower == "/quit" || cmdLower == "/exit") return CommandType::QUIT;
    
    return CommandType::UNKNOWN;
}

std::string CommandParser::getCommandName(CommandType type) {
    switch (type) {
        case CommandType::SIGNUP: return "/signup";
        case CommandType::LOGIN: return "/login";
        case CommandType::LOGOUT: return "/logout";
        case CommandType::DM: return "/dm";
        case CommandType::SENDFILE: return "/sendfile";
        case CommandType::ONLINE: return "/online";
        case CommandType::HELP: return "/help";
        case CommandType::QUIT: return "/quit";
        default: return "unknown";
    }
}

Command CommandParser::parse(const std::string& input) {
    Command command;
    command.rawInput = input;
    
    std::string trimmedInput = trim(input);
    if (trimmedInput.empty()) {
        return command;
    }
    
    // Special case: if doesn't start with /, it's not a command
    if (trimmedInput[0] != '/') {
        return command;
    }
    
    std::vector<std::string> tokens = tokenize(trimmedInput);
    if (tokens.empty()) {
        return command;
    }
    
    // First token is the command
    command.type = getCommandType(tokens[0]);
    
    // Rest are arguments
    for (size_t i = 1; i < tokens.size(); ++i) {
        command.args.push_back(tokens[i]);
    }
    
    // Special handling for /dm command - join all args after username into message
    if (command.type == CommandType::DM && command.args.size() > 1) {
        std::string username = command.args[0];
        std::string message;
        
        // Find the position after the username in the original input
        size_t pos = trimmedInput.find(username);
        if (pos != std::string::npos) {
            pos += username.length();
            // Skip whitespace
            while (pos < trimmedInput.length() && std::isspace(trimmedInput[pos])) {
                pos++;
            }
            message = trimmedInput.substr(pos);
        }
        
        command.args.clear();
        command.args.push_back(username);
        command.args.push_back(message);
    }
    
    return command;
}
