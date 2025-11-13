#include "feature_handler.h"
#include "ui_helper.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

FeatureHandler::FeatureHandler(Client* client) : client(client) {}

void FeatureHandler::handleKeylogger() {
    if (!client->getConnectionStatus()) {
        UIHelper::printError("Not connected to server");
        UIHelper::pause();
        return;
    }
    
    client->sendData("KEYLOG\n");
    keyloggerMenu();
}

void FeatureHandler::keyloggerMenu() {
    while (true) {
        UIHelper::printKeylogMenu();
        std::string choice = UIHelper::getInput("Enter your choice: ");
        
        if (choice == "1") {
            client->sendData("HOOK\n");
            UIHelper::printSuccess("Keylogger started on server");
        }
        else if (choice == "2") {
            client->sendData("UNHOOK\n");
            UIHelper::printSuccess("Keylogger stopped on server");
        }
        else if (choice == "3") {
            client->sendData("PRINT\n");
            std::string logs = client->receiveData();
            
            UIHelper::clearScreen();
            UIHelper::printSeparator();
            std::cout << "Logged Keys:" << std::endl;
            UIHelper::printSeparator();
            std::cout << logs << std::endl;
            UIHelper::printSeparator();
        }
        else if (choice == "0") {
            client->sendData("QUIT\n");
            break;
        }
        
        if (choice != "3") {
            UIHelper::pause();
        } else {
            UIHelper::pause();
        }
    }
}

void FeatureHandler::handleRegistry() {
    if (!client->getConnectionStatus()) {
        UIHelper::printError("Not connected to server");
        UIHelper::pause();
        return;
    }
    
    client->sendData("REGISTRY\n");
    registryMenu();
}

void FeatureHandler::registryMenu() {
    while (true) {
        UIHelper::printRegistryMenu();
        std::string choice = UIHelper::getInput("Enter your choice: ");
        
        if (choice == "1") {
            getRegistryValue();
        }
        else if (choice == "2") {
            setRegistryValue();
        }
        else if (choice == "3") {
            deleteRegistryValue();
        }
        else if (choice == "4") {
            createRegistryKey();
        }
        else if (choice == "5") {
            deleteRegistryKey();
        }
        else if (choice == "6") {
            importRegistryFile();
        }
        else if (choice == "0") {
            client->sendData("QUIT\n");
            break;
        }
        
        UIHelper::pause();
    }
}

void FeatureHandler::getRegistryValue() {
    client->sendData("SEND\n");
    client->sendData("Get value\n");
    
    std::string link = UIHelper::getInput("Enter registry path (e.g., HKEY_LOCAL_MACHINE\\SOFTWARE\\...): ");
    client->sendData(link + "\n");
    
    std::string valueName = UIHelper::getInput("Enter value name: ");
    client->sendData(valueName + "\n");
    
    client->sendData("\n"); // Empty value
    client->sendData("\n"); // Empty type
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
}

void FeatureHandler::setRegistryValue() {
    client->sendData("SEND\n");
    client->sendData("Set value\n");
    
    std::string link = UIHelper::getInput("Enter registry path: ");
    client->sendData(link + "\n");
    
    std::string valueName = UIHelper::getInput("Enter value name: ");
    client->sendData(valueName + "\n");
    
    std::string value = UIHelper::getInput("Enter value data: ");
    client->sendData(value + "\n");
    
    std::cout << "Value types: String, DWORD, Binary, Multi-String, Expandable String" << std::endl;
    std::string typeValue = UIHelper::getInput("Enter value type: ");
    client->sendData(typeValue + "\n");
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
}

void FeatureHandler::deleteRegistryValue() {
    client->sendData("SEND\n");
    client->sendData("Delete value\n");
    
    std::string link = UIHelper::getInput("Enter registry path: ");
    client->sendData(link + "\n");
    
    std::string valueName = UIHelper::getInput("Enter value name to delete: ");
    client->sendData(valueName + "\n");
    
    client->sendData("\n"); // Empty value
    client->sendData("\n"); // Empty type
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
}

void FeatureHandler::createRegistryKey() {
    client->sendData("SEND\n");
    client->sendData("Create key\n");
    
    std::string link = UIHelper::getInput("Enter registry path for new key: ");
    client->sendData(link + "\n");
    
    client->sendData("\n"); // Empty value name
    client->sendData("\n"); // Empty value
    client->sendData("\n"); // Empty type
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
}

void FeatureHandler::deleteRegistryKey() {
    client->sendData("SEND\n");
    client->sendData("Delete key\n");
    
    std::string link = UIHelper::getInput("Enter registry path to delete: ");
    client->sendData(link + "\n");
    
    client->sendData("\n"); // Empty value name
    client->sendData("\n"); // Empty value
    client->sendData("\n"); // Empty type
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
}

void FeatureHandler::importRegistryFile() {
    std::string filePath = UIHelper::getInput("Enter path to .reg file: ");
    
    std::ifstream file(filePath);
    if (!file.is_open()) {
        UIHelper::printError("Cannot open file");
        return;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    client->sendData("REG\n");
    client->sendData(buffer.str());
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
}

void FeatureHandler::handleProcess(bool onlyWindowedApps) {
    if (!client->getConnectionStatus()) {
        UIHelper::printError("Not connected to server");
        UIHelper::pause();
        return;
    }
    
    std::string processType = onlyWindowedApps ? "APPLICATION" : "PROCESS";
    client->sendData(processType + "\n");
    processMenu(processType);
}

void FeatureHandler::processMenu(const std::string& processType) {
    while (true) {
        UIHelper::printProcessMenu();
        std::string choice = UIHelper::getInput("Enter your choice: ");
        
        if (choice == "1") {
            viewProcessList(processType);
        }
        else if (choice == "2") {
            killProcessById(processType);
        }
        else if (choice == "3") {
            startProcessByName(processType);
        }
        else if (choice == "0") {
            client->sendData("QUIT\n");
            break;
        }
        
        UIHelper::pause();
    }
}

void FeatureHandler::viewProcessList(const std::string& processType) {
    client->sendData("XEM\n");
    
    std::string countStr = client->receiveData();
    int count = std::stoi(countStr);
    
    UIHelper::clearScreen();
    UIHelper::printSeparator();
    std::cout << "Process List (" << count << " processes)" << std::endl;
    UIHelper::printSeparator();
    printf("%-30s %-10s %-10s\n", "Name", "PID", "Threads");
    UIHelper::printSeparator();
    
    for (int i = 0; i < count; i++) {
        if (processType == "APPLICATION") {
            std::string ok = client->receiveData();
            if (ok != "ok") continue;
        }
        
        std::string name = client->receiveData();
        std::string pid = client->receiveData();
        std::string threads = client->receiveData();
        
        // Remove newlines using lambda to avoid conflict with Windows remove()
        auto removeNewline = [](std::string& s) {
            s.erase(std::remove_if(s.begin(), s.end(), [](char c) { return c == '\n'; }), s.end());
        };
        removeNewline(name);
        removeNewline(pid);
        removeNewline(threads);
        
        printf("%-30s %-10s %-10s\n", name.c_str(), pid.c_str(), threads.c_str());
    }
    
    UIHelper::printSeparator();
}

void FeatureHandler::killProcessById(const std::string& processType) {
    client->sendData("KILL\n");
    
    std::string pid = UIHelper::getInput("Enter Process ID to kill: ");
    
    client->sendData("KILLID\n");
    client->sendData(pid + "\n");
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
    
    client->sendData("QUIT\n");
}

void FeatureHandler::startProcessByName(const std::string& processType) {
    client->sendData("START\n");
    
    std::string processName = UIHelper::getInput("Enter process name (without .exe): ");
    
    client->sendData("STARTID\n");
    client->sendData(processName + "\n");
    
    std::string result = client->receiveData();
    UIHelper::printInfo("Result: " + result);
    
    client->sendData("QUIT\n");
}

void FeatureHandler::handleScreenshot() {
    if (!client->getConnectionStatus()) {
        UIHelper::printError("Not connected to server");
        UIHelper::pause();
        return;
    }
    
    client->sendData("TAKEPIC\n");
    
    UIHelper::printInfo("Taking screenshot...");
    client->sendData("TAKE\n");
    
    std::string sizeStr = client->receiveData();
    int size = std::stoi(sizeStr);
    
    UIHelper::printInfo("Receiving image data (" + std::to_string(size) + " bytes)...");
    
    std::vector<BYTE> imageData = client->receiveFile(size);
    
    std::string filename = "screenshot_" + std::to_string(time(NULL)) + ".bmp";
    std::ofstream file(filename, std::ios::binary);
    if (file.is_open()) {
        file.write((const char*)imageData.data(), imageData.size());
        file.close();
        UIHelper::printSuccess("Screenshot saved as: " + filename);
    } else {
        UIHelper::printError("Failed to save screenshot");
    }
    
    client->sendData("QUIT\n");
    UIHelper::pause();
}

void FeatureHandler::handleShutdown() {
    if (!client->getConnectionStatus()) {
        UIHelper::printError("Not connected to server");
        UIHelper::pause();
        return;
    }
    
    std::string confirm = UIHelper::getInput("Are you sure you want to shutdown the server? (yes/no): ");
    if (confirm == "yes" || confirm == "y") {
        client->sendData("SHUTDOWN\n");
        UIHelper::printInfo("Shutdown command sent to server");
        client->disconnect();
    }
    UIHelper::pause();
}
