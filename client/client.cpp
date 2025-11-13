#include "client.h"
#include <iostream>

Client::Client() : clientSocket(INVALID_SOCKET), isConnected(false) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed" << std::endl;
    }
}

Client::~Client() {
    disconnect();
    WSACleanup();
}

bool Client::connectToServer(const std::string& serverIP) {
    if (isConnected) {
        std::cout << "Already connected to server" << std::endl;
        return true;
    }
    
    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, serverIP.c_str(), &serverAddr.sin_addr);
    
    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Connection failed: " << WSAGetLastError() << std::endl;
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
        return false;
    }
    
    isConnected = true;
    std::cout << "Connected to server successfully!" << std::endl;
    return true;
}

std::string Client::receiveData() {
    char buffer[BUFFER_SIZE] = {0};
    int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
    
    if (bytesReceived <= 0) {
        isConnected = false;
        return "";
    }
    
    return std::string(buffer, bytesReceived);
}

bool Client::sendData(const std::string& data) {
    if (!isConnected) {
        std::cerr << "Not connected to server" << std::endl;
        return false;
    }
    
    int bytesSent = send(clientSocket, data.c_str(), data.length(), 0);
    if (bytesSent == SOCKET_ERROR) {
        std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
        isConnected = false;
        return false;
    }
    return true;
}

std::vector<BYTE> Client::receiveFile(int fileSize) {
    std::vector<BYTE> fileData(fileSize);
    int totalReceived = 0;
    
    while (totalReceived < fileSize) {
        int bytesReceived = recv(clientSocket, (char*)fileData.data() + totalReceived, 
                                fileSize - totalReceived, 0);
        if (bytesReceived <= 0) {
            break;
        }
        totalReceived += bytesReceived;
    }
    
    return fileData;
}

void Client::disconnect() {
    if (clientSocket != INVALID_SOCKET) {
        sendData("QUIT\n");
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    isConnected = false;
}
