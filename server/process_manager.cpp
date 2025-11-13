#include "process_manager.h"
#include <iostream>
#include <sstream>

ProcessManager::ProcessManager() {}

ProcessManager::~ProcessManager() {}

bool ProcessManager::hasMainWindow(DWORD processId) {
    struct EnumData {
        DWORD processId;
        bool hasWindow;
    };
    
    EnumData data = { processId, false };
    
    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
        EnumData* pData = (EnumData*)lParam;
        DWORD windowProcessId;
        GetWindowThreadProcessId(hwnd, &windowProcessId);
        
        if (windowProcessId == pData->processId && IsWindowVisible(hwnd)) {
            char title[256];
            if (GetWindowTextA(hwnd, title, sizeof(title)) > 0) {
                pData->hasWindow = true;
                return FALSE; // Stop enumeration
            }
        }
        return TRUE; // Continue enumeration
    }, (LPARAM)&data);
    
    return data.hasWindow;
}

std::vector<ProcessManager::ProcessInfo> ProcessManager::enumerateProcesses(bool onlyWindowedApps) {
    std::vector<ProcessInfo> processes;
    
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return processes;
    }
    
    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);
    
    if (Process32First(snapshot, &pe32)) {
        do {
            ProcessInfo info;
            info.name = pe32.szExeFile;
            info.pid = pe32.th32ProcessID;
            info.threadCount = pe32.cntThreads;
            info.hasWindow = hasMainWindow(pe32.th32ProcessID);
            
            if (!onlyWindowedApps || info.hasWindow) {
                processes.push_back(info);
            }
        } while (Process32Next(snapshot, &pe32));
    }
    
    CloseHandle(snapshot);
    return processes;
}

std::string ProcessManager::getProcessList(bool onlyWindowedApps) {
    std::vector<ProcessInfo> processes = enumerateProcesses(onlyWindowedApps);
    std::ostringstream oss;
    
    // Send count first
    oss << processes.size() << "\n";
    
    for (const auto& proc : processes) {
        if (onlyWindowedApps) {
            oss << "ok\n"; // Signal that this is a valid windowed app
        }
        
        // Remove .exe extension from name
        std::string displayName = proc.name;
        size_t pos = displayName.find(".exe");
        if (pos != std::string::npos) {
            displayName = displayName.substr(0, pos);
        }
        
        oss << displayName << "\n";
        oss << proc.pid << "\n";
        oss << proc.threadCount << "\n";
    }
    
    return oss.str();
}

std::string ProcessManager::killProcess(const std::string& pid) {
    try {
        DWORD processId = std::stoul(pid);
        
        HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, processId);
        if (hProcess == NULL) {
            return "Không tìm thấy process";
        }
        
        if (TerminateProcess(hProcess, 0)) {
            CloseHandle(hProcess);
            return "Đã diệt process";
        } else {
            CloseHandle(hProcess);
            return "Lỗi";
        }
    } catch (...) {
        return "Lỗi";
    }
}

std::string ProcessManager::startProcess(const std::string& processName) {
    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    
    if (CreateProcessA(NULL, (LPSTR)processName.c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return "Process đã được bật";
    } else {
        return "Lỗi";
    }
}
