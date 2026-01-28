#include "Display.h"
#include <cstdlib>

// ANSI color codes
const std::string Display::COLOR_RESET = "\033[0m";
const std::string Display::COLOR_RED = "\033[31m";
const std::string Display::COLOR_GREEN = "\033[32m";
const std::string Display::COLOR_YELLOW = "\033[33m";
const std::string Display::COLOR_BLUE = "\033[34m";
const std::string Display::COLOR_MAGENTA = "\033[35m";
const std::string Display::COLOR_CYAN = "\033[36m";
const std::string Display::COLOR_BOLD = "\033[1m";

void Display::showWelcome() {
    clearScreen();
    std::cout << COLOR_CYAN << COLOR_BOLD;
    std::cout << "\n";
    std::cout << "  ╔════════════════════════════════════════╗\n";
    std::cout << "  ║                                        ║\n";
    std::cout << "  ║        CLI CHAT NETWORK v1.0          ║\n";
    std::cout << "  ║                                        ║\n";
    std::cout << "  ║    Real-time Terminal Chat System     ║\n";
    std::cout << "  ║                                        ║\n";
    std::cout << "  ╚════════════════════════════════════════╝\n";
    std::cout << COLOR_RESET << "\n";
}

void Display::showPrompt(const std::string& username) {
    if (username.empty()) {
        std::cout << COLOR_BLUE << ">>> " << COLOR_RESET;
    } else {
        std::cout << COLOR_GREEN << username << COLOR_BLUE << " >>> " << COLOR_RESET;
    }
    std::cout.flush();
}

void Display::showMessage(const std::string& message) {
    std::cout << message << std::endl;
}

void Display::showError(const std::string& error) {
    std::cout << COLOR_RED << "[ERROR] " << error << COLOR_RESET << std::endl;
}

void Display::showSuccess(const std::string& message) {
    std::cout << COLOR_GREEN << "[SUCCESS] " << message << COLOR_RESET << std::endl;
}

void Display::showInfo(const std::string& info) {
    std::cout << COLOR_CYAN << "[INFO] " << info << COLOR_RESET << std::endl;
}

void Display::showHelp() {
    std::cout << COLOR_YELLOW << "\nAvailable Commands:\n" << COLOR_RESET;
    std::cout << "  " << COLOR_BOLD << "/signup <username> <password>" << COLOR_RESET 
              << " - Create a new account\n";
    std::cout << "  " << COLOR_BOLD << "/login <username> <password>" << COLOR_RESET 
              << "  - Login to your account\n";
    std::cout << "  " << COLOR_BOLD << "/dm <username> <message>" << COLOR_RESET 
              << "      - Send a direct message\n";
    std::cout << "  " << COLOR_BOLD << "/sendfile <username> <filepath>" << COLOR_RESET 
              << " - Send a file\n";
    std::cout << "  " << COLOR_BOLD << "/online" << COLOR_RESET 
              << "                         - List online users\n";
    std::cout << "  " << COLOR_BOLD << "/logout" << COLOR_RESET 
              << "                         - Logout from your account\n";
    std::cout << "  " << COLOR_BOLD << "/help" << COLOR_RESET 
              << "                           - Show this help message\n";
    std::cout << "  " << COLOR_BOLD << "/quit" << COLOR_RESET 
              << "                           - Exit the application\n";
    std::cout << std::endl;
}

void Display::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void Display::newLine() {
    std::cout << std::endl;
}

void Display::separator() {
    std::cout << COLOR_BLUE << "────────────────────────────────────────" << COLOR_RESET << std::endl;
}
