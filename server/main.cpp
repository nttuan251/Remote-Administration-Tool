#include "server.h"
#include <iostream>
#include <windows.h>

int main() {
    std::cout << "=== Remote Administration Tool - Server ===" << std::endl;
    std::cout << "Starting server..." << std::endl;
    
    Server server;
    
    if (!server.startServer()) {
        std::cerr << "Failed to start server" << std::endl;
        return 1;
    }
    
    std::cout << "Waiting for client connection..." << std::endl;
    
    if (!server.acceptClient()) {
        std::cerr << "Failed to accept client" << std::endl;
        return 1;
    }
    
    std::cout << "Client connected successfully!" << std::endl;
    
    // Main command loop
    while (true) {
        std::string command = server.receiveData();
        
        std::cout << "Received command: " << command << std::endl;
        
        if (command == "KEYLOG" || command == "KEYLOGGER") {
            std::cout << "Handling keylogger..." << std::endl;
            server.handleKeylog();
        }
        else if (command == "SHUTDOWN") {
            std::cout << "Shutdown requested..." << std::endl;
            server.handleShutdown();
            break;
        }
        else if (command == "REGISTRY") {
            std::cout << "Handling registry operations..." << std::endl;
            server.handleRegistry();
        }
        else if (command == "TAKEPIC" || command == "SCREENSHOT") {
            std::cout << "Taking screenshot..." << std::endl;
            server.handleTakePicture();
        }
        else if (command == "PROCESS") {
            std::cout << "Managing processes..." << std::endl;
            server.handleProcess();
        }
        else if (command == "APPLICATION") {
            std::cout << "Managing applications..." << std::endl;
            server.handleApplication();
        }
        else if (command == "QUIT") {
            std::cout << "Client disconnected" << std::endl;
            break;
        }
        else {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }
    
    server.closeConnection();
    std::cout << "Server closed" << std::endl;
    
    return 0;
}
