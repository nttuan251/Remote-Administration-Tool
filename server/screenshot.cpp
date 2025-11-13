#include "screenshot.h"
#include <iostream>

Screenshot::Screenshot() {}

Screenshot::~Screenshot() {}

bool Screenshot::saveBitmapToMemory(HBITMAP hBitmap, std::vector<BYTE>& buffer) {
    BITMAP bmp;
    GetObject(hBitmap, sizeof(BITMAP), &bmp);
    
    BITMAPINFOHEADER bi;
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = bmp.bmWidth;
    bi.biHeight = bmp.bmHeight;
    bi.biPlanes = 1;
    bi.biBitCount = 32;
    bi.biCompression = BI_RGB;
    bi.biSizeImage = 0;
    bi.biXPelsPerMeter = 0;
    bi.biYPelsPerMeter = 0;
    bi.biClrUsed = 0;
    bi.biClrImportant = 0;
    
    DWORD dwBmpSize = ((bmp.bmWidth * bi.biBitCount + 31) / 32) * 4 * bmp.bmHeight;
    
    BITMAPFILEHEADER bmfHeader;
    bmfHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    bmfHeader.bfSize = dwBmpSize + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    bmfHeader.bfType = 0x4D42; // "BM"
    
    buffer.resize(bmfHeader.bfSize);
    
    // Copy file header
    memcpy(buffer.data(), &bmfHeader, sizeof(BITMAPFILEHEADER));
    
    // Copy info header
    memcpy(buffer.data() + sizeof(BITMAPFILEHEADER), &bi, sizeof(BITMAPINFOHEADER));
    
    // Get bitmap bits
    HDC hdc = GetDC(NULL);
    GetDIBits(hdc, hBitmap, 0, bmp.bmHeight, 
              buffer.data() + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER),
              (BITMAPINFO*)&bi, DIB_RGB_COLORS);
    ReleaseDC(NULL, hdc);
    
    return true;
}

std::vector<BYTE> Screenshot::captureScreen() {
    std::vector<BYTE> imageData;
    
    // Set DPI awareness to get true screen dimensions
    SetProcessDPIAware();
    
    // Get the primary monitor handle
    HMONITOR hMonitor = MonitorFromWindow(GetDesktopWindow(), MONITOR_DEFAULTTOPRIMARY);
    
    // Get monitor info to get the actual resolution
    MONITORINFOEX monitorInfo;
    monitorInfo.cbSize = sizeof(MONITORINFOEX);
    GetMonitorInfo(hMonitor, &monitorInfo);
    
    // Get screen DC
    HDC hdcScreen = GetDC(NULL);
    
    // Get actual physical screen dimensions (ignoring DPI scaling)
    int screenWidth = GetDeviceCaps(hdcScreen, HORZRES);
    int screenHeight = GetDeviceCaps(hdcScreen, VERTRES);
    
    // Alternative method using virtual screen (captures all monitors)
    // int screenWidth = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    // int screenHeight = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    // int screenX = GetSystemMetrics(SM_XVIRTUALSCREEN);
    // int screenY = GetSystemMetrics(SM_YVIRTUALSCREEN);
    
    std::cout << "Capturing screen: " << screenWidth << "x" << screenHeight << std::endl;
    
    // Create compatible DC and bitmap
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdcScreen, screenWidth, screenHeight);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdcMem, hBitmap);
    
    // Copy screen to bitmap
    BitBlt(hdcMem, 0, 0, screenWidth, screenHeight, hdcScreen, 0, 0, SRCCOPY);
    
    // Save to memory
    saveBitmapToMemory(hBitmap, imageData);
    
    // Cleanup
    SelectObject(hdcMem, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(NULL, hdcScreen);
    
    return imageData;
}
