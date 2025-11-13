#ifndef SCREENSHOT_H
#define SCREENSHOT_H

#include <windows.h>
#include <vector>
#include <string>

class Screenshot {
public:
    Screenshot();
    ~Screenshot();
    
    std::vector<BYTE> captureScreen();
    
private:
    bool saveBitmapToMemory(HBITMAP hBitmap, std::vector<BYTE>& buffer);
};

#endif // SCREENSHOT_H
