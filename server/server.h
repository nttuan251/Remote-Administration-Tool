#ifndef SERVER_H
#define SERVER_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

#define PORT 5656
#define BUFFER_SIZE 8192

class Server {
private:
    SOCKET serverSocket;
    SOCKET clientSocket;
    struct sockaddr_in serverAddr;
    
public:
    Server();
    ~Server();
    
    bool startServer();
    bool acceptClient();
    std::string receiveData();
    bool sendData(const std::string& data);
    void closeConnection();
    
    // Feature handlers
    void handleKeylog();
    void handleShutdown();
    void handleRegistry();
    void handleTakePicture();
    void handleProcess();
    void handleApplication();
    
    SOCKET getClientSocket() { return clientSocket; }
};

#endif // SERVER_H
