# 🔨 Hướng dẫn Build Server và Client C++

## Yêu cầu

### Cài đặt MinGW-w64 (Compiler)

Bạn cần cài đặt GCC compiler cho Windows. Có 2 cách:

#### Cách 1: MSYS2 (Khuyến nghị - dễ nhất)

1. **Tải MSYS2**: https://www.msys2.org/
2. **Cài đặt** MSYS2 (mặc định vào `C:\msys64`)
3. **Mở MSYS2 terminal** và chạy:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make
   ```
4. **Thêm vào PATH** (PowerShell với quyền Admin):
   ```powershell
   [Environment]::SetEnvironmentVariable("Path", $env:Path + ";C:\msys64\mingw64\bin", "Machine")
   ```
5. **Restart PowerShell** và kiểm tra:
   ```powershell
   g++ --version
   ```

#### Cách 2: WinLibs (Standalone)

1. **Tải WinLibs**: https://winlibs.com/
2. Chọn phiên bản UCRT runtime (GCC 13.x)
3. Giải nén vào `C:\mingw64`
4. **Thêm vào PATH**: `C:\mingw64\bin`
5. Restart và kiểm tra:
   ```powershell
   g++ --version
   ```

## Build dễ dàng với Script

### Cách 1: Build tất cả (Khuyến nghị)

Chạy file `build_all.bat` từ thư mục gốc:
```powershell
.\build_all.bat
```

Script này sẽ:
- ✅ Kiểm tra compiler có sẵn không
- ✅ Build server.exe
- ✅ Build client.exe
- ✅ Báo lỗi nếu có

### Cách 2: Build riêng từng phần

**Build Server:**
```powershell
cd server
.\build.bat
```

**Build Client:**
```powershell
cd client
.\build.bat
```

### Cách 3: Sử dụng Start System

Chạy `start_system.bat` và chọn option 5:
```powershell
.\start_system.bat
```

## Build bằng Makefile (Nâng cao)

Nếu bạn muốn dùng make command:

### Build Server
```powershell
cd server
mingw32-make clean
mingw32-make
```

### Build Client
```powershell
cd client
mingw32-make clean
mingw32-make
```

## Build thủ công (Manual)

### Server
```powershell
cd server
g++ -std=c++11 -Wall -O2 main.cpp server.cpp keylogger.cpp process_manager.cpp registry_manager.cpp screenshot.cpp -o server.exe -lws2_32 -lgdi32
```

### Client
```powershell
cd client
g++ -std=c++11 -Wall -O2 main.cpp client.cpp ui_helper.cpp feature_handler.cpp -o client.exe -lws2_32
```

## Kiểm tra sau khi Build

Sau khi build thành công, bạn sẽ có:
- ✅ `server\server.exe` (~500KB)
- ✅ `client\client.exe` (~300KB)

Kiểm tra:
```powershell
dir server\*.exe
dir client\*.exe
```

## Troubleshooting

### Lỗi: 'g++' is not recognized

**Nguyên nhân**: MinGW chưa được cài hoặc chưa thêm vào PATH

**Giải pháp**:
1. Kiểm tra MinGW đã cài chưa
2. Thêm vào PATH (xem phần "Cài đặt MinGW-w64" ở trên)
3. Restart PowerShell/CMD
4. Thử lại: `g++ --version`

### Lỗi: undefined reference to 'WSAStartup'

**Nguyên nhân**: Thiếu library ws2_32

**Giải pháp**: Đảm bảo compile với flag `-lws2_32`
```powershell
g++ ... -o server.exe -lws2_32 -lgdi32
```

### Lỗi: cannot find -lgdi32

**Nguyên nhân**: Thiếu GDI32 library

**Giải pháp**: Cài đặt đầy đủ MinGW-w64 (không phải MinGW cũ)

### Lỗi: Permission Denied khi chạy .exe

**Nguyên nhân**: 
- Antivirus chặn
- File đang được sử dụng

**Giải pháp**:
1. Tạm tắt antivirus
2. Đóng các terminal đang chạy server/client
3. Thêm thư mục vào exclusion list của Windows Defender

### Build thành công nhưng không chạy được

**Giải pháp**:
1. Chạy với quyền Administrator
2. Kiểm tra Windows Defender
3. Thử chạy trong PowerShell thay vì Explorer

## Clean Build

Để xóa các file build và build lại từ đầu:

### Tự động
```powershell
cd server
mingw32-make clean

cd ..\client  
mingw32-make clean
```

### Thủ công
```powershell
# Xóa object files
del server\*.o
del client\*.o

# Xóa executables
del server\server.exe
del client\client.exe
```

## Các tùy chọn Build

### Debug Build (có thông tin debug)
```powershell
g++ -std=c++11 -Wall -g -DDEBUG main.cpp ... -o server_debug.exe -lws2_32 -lgdi32
```

### Release Build (tối ưu hóa)
```powershell
g++ -std=c++11 -Wall -O3 -DNDEBUG main.cpp ... -o server.exe -lws2_32 -lgdi32
```

### Static Linking (không cần DLL)
```powershell
g++ -std=c++11 -static-libgcc -static-libstdc++ main.cpp ... -o server.exe -lws2_32 -lgdi32
```

## Sau khi Build xong

### Kiểm tra hoạt động

1. **Test Server:**
   ```powershell
   cd server
   .\server.exe
   ```
   Phải hiển thị: `Server started on port 5656`

2. **Test Client (terminal khác):**
   ```powershell
   cd client
   .\client.exe
   ```
   Chọn option 1 và kết nối đến `127.0.0.1`

3. **Hoặc dùng Web Client:**
   ```powershell
   cd web_client
   npm start
   ```
   Truy cập: `http://localhost:8080`

## File cấu trúc sau khi Build

```
Source_CPP/
├── server/
│   ├── *.cpp, *.h          # Source files
│   ├── *.o                 # Object files (build artifacts)
│   ├── server.exe          # ✅ Executable
│   ├── Makefile
│   └── build.bat
├── client/
│   ├── *.cpp, *.h
│   ├── *.o
│   ├── client.exe          # ✅ Executable
│   ├── Makefile
│   └── build.bat
└── build_all.bat           # Build script
```

## Tips

💡 **Tip 1**: Dùng `build_all.bat` cho lần build đầu tiên  
💡 **Tip 2**: Build trong PowerShell (không phải Git Bash)  
💡 **Tip 3**: Nếu code thay đổi, chỉ cần chạy lại build script  
💡 **Tip 4**: File .exe có thể copy sang máy khác (cùng Windows)  
💡 **Tip 5**: Dùng Web Client thay vì Console Client cho tiện lợi  

---

**Thành công! 🎉** Bây giờ bạn đã có server.exe và client.exe để sử dụng!
