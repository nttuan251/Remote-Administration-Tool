#include "client.h"
#include "ui_helper.h"
#include "feature_handler.h"
#include <iostream>

int main() {
    Client client;
    FeatureHandler featureHandler(&client);
    
    while (true) {
        UIHelper::printMenu();
        std::string choice = UIHelper::getInput("Enter your choice: ");
        
        if (choice == "1") {
            std::string serverIP = UIHelper::getInput("Enter server IP address: ");
            if (client.connectToServer(serverIP)) {
                UIHelper::printSuccess("Connected to server successfully!");
            } else {
                UIHelper::printError("Failed to connect to server");
            }
            UIHelper::pause();
        }
        else if (choice == "2") {
            featureHandler.handleKeylogger();
        }
        else if (choice == "3") {
            featureHandler.handleRegistry();
        }
        else if (choice == "4") {
            featureHandler.handleProcess(false); // All processes
        }
        else if (choice == "5") {
            featureHandler.handleProcess(true); // Only windowed applications
        }
        else if (choice == "6") {
            featureHandler.handleScreenshot();
        }
        else if (choice == "7") {
            featureHandler.handleShutdown();
        }
        else if (choice == "0") {
            if (client.getConnectionStatus()) {
                client.disconnect();
            }
            UIHelper::printInfo("Exiting...");
            break;
        }
        else {
            UIHelper::printError("Invalid choice!");
            UIHelper::pause();
        }
    }
    
    return 0;
}
