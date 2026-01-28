#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>
#include <iostream>

class Display {
public:
    // Display methods
    static void showWelcome();
    static void showPrompt(const std::string& username = "");
    static void showMessage(const std::string& message);
    static void showError(const std::string& error);
    static void showSuccess(const std::string& message);
    static void showInfo(const std::string& info);
    static void showHelp();
    
    // Formatting
    static void clearScreen();
    static void newLine();
    static void separator();
    
    // Colors (ANSI codes)
    static const std::string COLOR_RESET;
    static const std::string COLOR_RED;
    static const std::string COLOR_GREEN;
    static const std::string COLOR_YELLOW;
    static const std::string COLOR_BLUE;
    static const std::string COLOR_MAGENTA;
    static const std::string COLOR_CYAN;
    static const std::string COLOR_BOLD;
};

#endif // DISPLAY_H
