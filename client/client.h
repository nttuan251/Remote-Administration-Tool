#ifndef CLIENT_H
#define CLIENT_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>
#include <vector>

#pragma comment(lib, "ws2_32.lib")

#define PORT 5656
#define BUFFER_SIZE 8192

class Client {
private:
    SOCKET clientSocket;
    struct sockaddr_in serverAddr;
    bool isConnected;
    
public:
    Client();
    ~Client();
    
    bool connectToServer(const std::string& serverIP);
    std::string receiveData();
    bool sendData(const std::string& data);
    std::vector<BYTE> receiveFile(int fileSize);
    void disconnect();
    
    bool getConnectionStatus() const { return isConnected; }
};

#endif // CLIENT_H
