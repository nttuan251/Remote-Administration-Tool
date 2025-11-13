#ifndef UI_HELPER_H
#define UI_HELPER_H

#include <string>
#include <iostream>
#include <vector>

class UIHelper {
public:
    static void clearScreen();
    static void printMenu();
    static void printSeparator();
    static std::string getInput(const std::string& prompt);
    static void printError(const std::string& message);
    static void printSuccess(const std::string& message);
    static void printInfo(const std::string& message);
    static void pause();
    
    // Feature-specific menus
    static void printKeylogMenu();
    static void printRegistryMenu();
    static void printProcessMenu();
};

#endif // UI_HELPER_H
