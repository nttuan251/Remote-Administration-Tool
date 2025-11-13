#include "server.h"
#include "keylogger.h"
#include "process_manager.h"
#include "registry_manager.h"
#include "screenshot.h"
#include <iostream>
#include <sstream>

Server::Server() : serverSocket(INVALID_SOCKET), clientSocket(INVALID_SOCKET) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed" << std::endl;
    }
}

Server::~Server() {
    closeConnection();
    WSACleanup();
}

bool Server::startServer() {
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
    
    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        return false;
    }
    
    if (listen(serverSocket, 5) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        return false;
    }
    
    std::cout << "Server started on port " << PORT << std::endl;
    return true;
}

bool Server::acceptClient() {
    struct sockaddr_in clientAddr;
    int clientAddrLen = sizeof(clientAddr);
    
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrLen);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    
    std::cout << "Client connected" << std::endl;
    return true;
}

std::string Server::receiveData() {
    char buffer[BUFFER_SIZE] = {0};
    int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
    
    if (bytesReceived <= 0) {
        return "QUIT";
    }
    
    std::string data(buffer, bytesReceived);
    
    // Remove trailing whitespace (newlines, spaces, etc.)
    size_t end = data.find_last_not_of(" \t\n\r");
    if (end != std::string::npos) {
        data = data.substr(0, end + 1);
    }
    
    return data;
}

bool Server::sendData(const std::string& data) {
    int bytesSent = send(clientSocket, data.c_str(), data.length(), 0);
    if (bytesSent == SOCKET_ERROR) {
        std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

void Server::closeConnection() {
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    if (serverSocket != INVALID_SOCKET) {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }
}

void Server::handleKeylog() {
    Keylogger keylogger;
    std::string command;
    bool autoSend = false;
    int messageCounter = 0;
    
    std::cout << "Entered keylogger mode" << std::endl;
    
    // Clear old logs when entering keylogger mode
    keylogger.clearLogs();
    std::cout << "Old keylogger logs cleared" << std::endl;
    
    // Set socket to non-blocking mode
    u_long mode = 1;
    ioctlsocket(clientSocket, FIONBIO, &mode);
    
    while (true) {
        // Process Windows messages for keyboard hook
        MSG msg;
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        
        // Check for client commands (non-blocking)
        char buffer[BUFFER_SIZE] = {0};
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytesReceived > 0) {
            command = std::string(buffer, bytesReceived);
            // Remove trailing whitespace
            size_t end = command.find_last_not_of(" \t\n\r");
            if (end != std::string::npos) {
                command = command.substr(0, end + 1);
            }
            
            std::cout << "Keylogger command: " << command << std::endl;
            
            if (command == "HOOK") {
                keylogger.startLogging();
                autoSend = true;
                
                // Send the started message that was just written to file
                std::string newLogs = keylogger.getNewLogs();
                if (!newLogs.empty()) {
                    sendData("KEYLOG_UPDATE:" + newLogs);
                }
            }
            else if (command == "UNHOOK") {
                keylogger.stopLogging();
                autoSend = false;
                
                // Send the stopped message that was just written to file
                std::string newLogs = keylogger.getNewLogs();
                if (!newLogs.empty()) {
                    sendData("KEYLOG_UPDATE:" + newLogs);
                }
            }
            else if (command == "PRINT") {
                std::string logs = keylogger.getLogs();
                if (logs.empty()) {
                    logs = "[No keys logged yet]\n";
                }
                sendData(logs);
                std::cout << "Sent " << logs.length() << " bytes of logs" << std::endl;
            }
            else if (command == "QUIT") {
                keylogger.stopLogging();
                std::cout << "Exiting keylogger mode" << std::endl;
                break;
            }
            else {
                // Ignore unknown commands in keylogger mode
                std::cout << "Ignoring command in keylogger mode: " << command << std::endl;
            }
        }
        else if (bytesReceived == 0) {
            // Connection closed
            std::cout << "Client disconnected" << std::endl;
            break;
        }
        
        // Auto-send logs every 100 iterations (~1 second) when hook is active
        if (autoSend) {
            messageCounter++;
            if (messageCounter >= 100) {
                messageCounter = 0;
                // Use getNewLogs() to only send new keystrokes, not all logs
                std::string logs = keylogger.getNewLogs();
                if (!logs.empty()) {
                    sendData("KEYLOG_UPDATE:" + logs);
                    std::cout << "Auto-sent new logs: " << logs.length() << " bytes" << std::endl;
                }
            }
        }
        
        // Small sleep to prevent high CPU usage
        Sleep(10);
    }
    
    // Flush any remaining data in socket buffer
    char flushBuffer[BUFFER_SIZE];
    int available = 0;
    ioctlsocket(clientSocket, FIONREAD, (u_long*)&available);
    if (available > 0) {
        recv(clientSocket, flushBuffer, BUFFER_SIZE, 0);
        std::cout << "Flushed " << available << " bytes from buffer" << std::endl;
    }
    
    // Restore blocking mode
    mode = 0;
    ioctlsocket(clientSocket, FIONBIO, &mode);
}

void Server::handleShutdown() {
    system("shutdown /s /t 0");
}

void Server::handleRegistry() {
    RegistryManager regManager;
    std::string command;
    
    while (true) {
        command = receiveData();
        
        if (command == "REG") {
            std::string regContent = receiveData();
            std::string result = regManager.importRegistry(regContent);
            sendData(result + "\n");
        }
        else if (command == "SEND") {
            std::string option = receiveData();
            std::string link = receiveData();
            std::string valueName = receiveData();
            std::string value = receiveData();
            std::string typeValue = receiveData();
            
            std::string result = regManager.handleRegistryOperation(
                option, link, valueName, value, typeValue
            );
            sendData(result + "\n");
        }
        else if (command == "QUIT") {
            break;
        }
    }
}

void Server::handleTakePicture() {
    Screenshot screenshot;
    std::string command;
    
    std::cout << "Entered screenshot mode" << std::endl;
    
    while (true) {
        command = receiveData();
        std::cout << "Screenshot command received: " << command << std::endl;
        
        if (command == "TAKE") {
            std::cout << "Capturing screenshot..." << std::endl;
            std::vector<BYTE> imageData = screenshot.captureScreen();
            std::cout << "Screenshot captured, size: " << imageData.size() << " bytes" << std::endl;
            
            // Send size first
            std::string sizeStr = std::to_string(imageData.size()) + "\n";
            sendData(sizeStr);
            
            // Send image data
            send(clientSocket, (const char*)imageData.data(), imageData.size(), 0);
            std::cout << "Screenshot sent to client" << std::endl;
        }
        else if (command == "QUIT") {
            std::cout << "Exiting screenshot mode" << std::endl;
            break;
        }
    }
}

void Server::handleProcess() {
    ProcessManager procManager;
    std::string command;
    
    while (true) {
        command = receiveData();
        
        if (command == "XEM") {
            std::string processList = procManager.getProcessList(false);
            sendData(processList);
        }
        else if (command == "KILL") {
            std::string subCommand;
            while (true) {
                subCommand = receiveData();
                if (subCommand == "KILLID") {
                    std::string pid = receiveData();
                    std::string result = procManager.killProcess(pid);
                    sendData(result + "\n");
                }
                else if (subCommand == "QUIT") {
                    break;
                }
            }
        }
        else if (command == "START") {
            std::string subCommand;
            while (true) {
                subCommand = receiveData();
                if (subCommand == "STARTID") {
                    std::string processName = receiveData();
                    std::string result = procManager.startProcess(processName + ".exe");
                    sendData(result + "\n");
                }
                else if (subCommand == "QUIT") {
                    break;
                }
            }
        }
        else if (command == "QUIT") {
            break;
        }
    }
}

void Server::handleApplication() {
    ProcessManager procManager;
    std::string command;
    
    while (true) {
        command = receiveData();
        
        if (command == "XEM") {
            std::string appList = procManager.getProcessList(true);
            sendData(appList);
        }
        else if (command == "KILL") {
            std::string subCommand;
            while (true) {
                subCommand = receiveData();
                if (subCommand == "KILLID") {
                    std::string pid = receiveData();
                    std::string result = procManager.killProcess(pid);
                    sendData(result + "\n");
                }
                else if (subCommand == "QUIT") {
                    break;
                }
            }
        }
        else if (command == "START") {
            std::string subCommand;
            while (true) {
                subCommand = receiveData();
                if (subCommand == "STARTID") {
                    std::string processName = receiveData();
                    std::string result = procManager.startProcess(processName + ".exe");
                    sendData(result + "\n");
                }
                else if (subCommand == "QUIT") {
                    break;
                }
            }
        }
        else if (command == "QUIT") {
            break;
        }
    }
}
