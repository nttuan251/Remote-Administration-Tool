#include "ui_helper.h"
#include <cstdlib>

void UIHelper::clearScreen() {
    system("cls");
}

void UIHelper::printSeparator() {
    std::cout << "==========================================" << std::endl;
}

void UIHelper::printMenu() {
    clearScreen();
    printSeparator();
    std::cout << "  Remote Administration Tool - Client" << std::endl;
    printSeparator();
    std::cout << "1. Connect to Server" << std::endl;
    std::cout << "2. Keylogger" << std::endl;
    std::cout << "3. Registry Editor" << std::endl;
    std::cout << "4. Process Manager" << std::endl;
    std::cout << "5. Application Manager" << std::endl;
    std::cout << "6. Take Screenshot" << std::endl;
    std::cout << "7. Shutdown Server" << std::endl;
    std::cout << "0. Exit" << std::endl;
    printSeparator();
}

std::string UIHelper::getInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void UIHelper::printError(const std::string& message) {
    std::cout << "[ERROR] " << message << std::endl;
}

void UIHelper::printSuccess(const std::string& message) {
    std::cout << "[SUCCESS] " << message << std::endl;
}

void UIHelper::printInfo(const std::string& message) {
    std::cout << "[INFO] " << message << std::endl;
}

void UIHelper::pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

void UIHelper::printKeylogMenu() {
    clearScreen();
    printSeparator();
    std::cout << "  Keylogger Manager" << std::endl;
    printSeparator();
    std::cout << "1. Start Keylogger (HOOK)" << std::endl;
    std::cout << "2. Stop Keylogger (UNHOOK)" << std::endl;
    std::cout << "3. Print Logged Keys" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
    printSeparator();
}

void UIHelper::printRegistryMenu() {
    clearScreen();
    printSeparator();
    std::cout << "  Registry Editor" << std::endl;
    printSeparator();
    std::cout << "1. Get Registry Value" << std::endl;
    std::cout << "2. Set Registry Value" << std::endl;
    std::cout << "3. Delete Registry Value" << std::endl;
    std::cout << "4. Create Registry Key" << std::endl;
    std::cout << "5. Delete Registry Key" << std::endl;
    std::cout << "6. Import Registry File" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
    printSeparator();
}

void UIHelper::printProcessMenu() {
    clearScreen();
    printSeparator();
    std::cout << "  Process Manager" << std::endl;
    printSeparator();
    std::cout << "1. View Processes" << std::endl;
    std::cout << "2. Kill Process" << std::endl;
    std::cout << "3. Start Process" << std::endl;
    std::cout << "0. Back to Main Menu" << std::endl;
    printSeparator();
}
