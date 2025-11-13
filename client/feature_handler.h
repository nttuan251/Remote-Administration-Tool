#ifndef FEATURE_HANDLER_H
#define FEATURE_HANDLER_H

#include "client.h"
#include <string>

class FeatureHandler {
private:
    Client* client;
    
public:
    FeatureHandler(Client* client);
    
    void handleKeylogger();
    void handleRegistry();
    void handleProcess(bool onlyWindowedApps);
    void handleScreenshot();
    void handleShutdown();
    
private:
    void keyloggerMenu();
    void registryMenu();
    void processMenu(const std::string& processType);
    
    void viewProcessList(const std::string& processType);
    void killProcessById(const std::string& processType);
    void startProcessByName(const std::string& processType);
    
    void getRegistryValue();
    void setRegistryValue();
    void deleteRegistryValue();
    void createRegistryKey();
    void deleteRegistryKey();
    void importRegistryFile();
};

#endif // FEATURE_HANDLER_H
