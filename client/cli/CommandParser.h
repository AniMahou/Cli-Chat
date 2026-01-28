#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <string>
#include <vector>

enum class CommandType {
    SIGNUP,
    LOGIN,
    LOGOUT,
    DM,
    SENDFILE,
    ONLINE,
    HELP,
    QUIT,
    UNKNOWN
};

struct Command {
    CommandType type;
    std::vector<std::string> args;
    std::string rawInput;
    
    Command() : type(CommandType::UNKNOWN) {}
    Command(CommandType t) : type(t) {}
};

class CommandParser {
public:
    static Command parse(const std::string& input);
    static CommandType getCommandType(const std::string& cmd);
    static std::string getCommandName(CommandType type);
    
private:
    static std::vector<std::string> tokenize(const std::string& input);
    static std::string trim(const std::string& str);
};

#endif // COMMAND_PARSER_H
