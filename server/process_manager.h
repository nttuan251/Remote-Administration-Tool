#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <vector>

class ProcessManager {
public:
    ProcessManager();
    ~ProcessManager();
    
    std::string getProcessList(bool onlyWindowedApps);
    std::string killProcess(const std::string& pid);
    std::string startProcess(const std::string& processName);
    
private:
    struct ProcessInfo {
        std::string name;
        DWORD pid;
        int threadCount;
        bool hasWindow;
    };
    
    std::vector<ProcessInfo> enumerateProcesses(bool onlyWindowedApps);
    bool hasMainWindow(DWORD processId);
};

#endif // PROCESS_MANAGER_H
