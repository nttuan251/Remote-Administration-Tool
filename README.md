# Remote Administration Tool

## ⚡ Quick Start

**Lần đầu tiên:**
```powershell
.\setup_complete.bat    # Setup toàn bộ (MinGW + Node.js + Build)
.\start_system.bat      # Khởi động hệ thống
```

**Lần sau:**
```powershell
.\start_system.bat      # Chọn option 3
```

📖 **Chi tiết**: Xem [QUICKSTART.md](QUICKSTART.md)

## Mô tả

Đây là một ứng dụng quản trị từ xa (Remote Administration Tool) bao gồm:
- **Server**: Chạy trên máy bị điều khiển
- **Client Console**: Chạy trên máy điều khiển (giao diện dòng lệnh)
- **Web Client** ⭐ NEW: Giao diện web hiện đại để điều khiển qua browser

### Tính năng

#### Server
1. **Keylogger**: Ghi lại các phím người dùng nhấn
2. **Registry Editor**: Thao tác với Windows Registry (đọc, ghi, xóa keys/values)
3. **Process Manager**: Quản lý các process (xem danh sách, kill, start)
4. **Application Manager**: Quản lý các ứng dụng có giao diện
5. **Screenshot**: Chụp ảnh màn hình
6. **Shutdown**: Tắt máy từ xa

#### Client
- **Console Client**: Giao diện console để điều khiển server
- **Web Client** ⭐: Giao diện web hiện đại, truy cập từ bất kỳ thiết bị nào
- Kết nối qua TCP/IP socket
- Menu tương tác thân thiện

## 🌐 Web Client (Khuyến nghị)

**Tính năng nổi bật:**
- ✨ Giao diện web hiện đại, responsive
- 🌐 Điều khiển từ bất kỳ thiết bị nào trong LAN (PC, laptop, điện thoại, tablet)
- 📱 Hỗ trợ mobile browsers
- 🎨 Dark theme chuyên nghiệp
- 📊 Console log real-time

### Quick Start - Web Client

1. **Cài đặt Node.js**: Tải từ https://nodejs.org/
2. **Setup & Start Web Server**:
```powershell
cd web_client
npm install
npm start
```
3. **Truy cập**: Mở browser và vào `http://localhost:8080`
4. **Kết nối**: Nhập IP của máy chạy RAT Server và nhấn "Kết nối"

📖 **Xem hướng dẫn chi tiết**: [web_client/README.md](web_client/README.md)

## Yêu cầu hệ thống

- **Hệ điều hành**: Windows 7 trở lên
- **Compiler**: MinGW-w64 hoặc Visual Studio với C++ compiler
- **Libraries**: 
  - WinSock2 (ws2_32.lib)
  - GDI32 (gdi32.lib)
  - Windows API

## Cài đặt MinGW-w64

### Cách 1: Sử dụng MSYS2 (Khuyến nghị)
```powershell
# Tải và cài đặt MSYS2 từ https://www.msys2.org/

# Mở MSYS2 terminal và chạy:
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make

# Thêm vào PATH (trong PowerShell):
$env:Path += ";C:\msys64\mingw64\bin"
```

### Cách 2: Tải trực tiếp
Tải MinGW-w64 từ: https://sourceforge.net/projects/mingw-w64/

## Biên dịch

⚡ **Cách nhanh nhất**: Chạy `build_all.bat`

```powershell
.\build_all.bat
```

📖 **Hướng dẫn chi tiết**: Xem [BUILD_GUIDE.md](BUILD_GUIDE.md)

### Server (Thủ công)
```powershell
cd server
.\build.bat
# hoặc
mingw32-make
```

### Client (Thủ công)
```powershell
cd client
.\build.bat
# hoặc
mingw32-make
```

## Sử dụng

### 1. Chạy Server (trên máy bị điều khiển)
```powershell
cd server
.\server.exe
```

Server sẽ lắng nghe trên port 5656.

### 2. Chạy Client (trên máy điều khiển)
```powershell
cd client
.\client.exe
```

### 3. Kết nối
1. Trong Client, chọn option 1 (Connect to Server)
2. Nhập địa chỉ IP của máy Server (ví dụ: 192.168.1.100)
3. Sau khi kết nối thành công, bạn có thể sử dụng các tính năng

### 4. Các tính năng chính

#### Keylogger
- **HOOK**: Bắt đầu ghi phím
- **UNHOOK**: Dừng ghi phím
- **PRINT**: In ra các phím đã ghi

#### Registry Editor
- **Get value**: Lấy giá trị từ registry
  - Ví dụ path: `HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion`
- **Set value**: Ghi giá trị vào registry
- **Delete value**: Xóa giá trị
- **Create key**: Tạo key mới
- **Delete key**: Xóa key
- **Import file**: Import file .reg

#### Process Manager
- **View**: Xem danh sách tất cả các process
- **Kill**: Kết thúc process theo PID
- **Start**: Khởi động process mới

#### Application Manager
- **View**: Xem danh sách các ứng dụng có cửa sổ
- **Kill**: Đóng ứng dụng
- **Start**: Mở ứng dụng mới

#### Screenshot
- Chụp màn hình và lưu file .bmp về máy client

#### Shutdown
- Tắt máy server từ xa

## Cấu trúc thư mục

```
Source_CPP/
├── server/
│   ├── main.cpp              # Entry point cho server
│   ├── server.h/cpp          # Socket server và command handler
│   ├── keylogger.h/cpp       # Keylogger sử dụng Windows Hook
│   ├── process_manager.h/cpp # Quản lý processes
│   ├── registry_manager.h/cpp# Thao tác registry
│   ├── screenshot.h/cpp      # Chụp màn hình
│   └── Makefile              # Build script
│
└── client/
    ├── main.cpp              # Entry point cho client
    ├── client.h/cpp          # Socket client
    ├── ui_helper.h/cpp       # Giao diện console
    ├── feature_handler.h/cpp # Xử lý các tính năng
    └── Makefile              # Build script
```

## Lưu ý bảo mật

⚠️ **CẢNH BÁO**: Đây là công cụ mạnh mẽ có khả năng điều khiển toàn bộ hệ thống.

- **CHỈ sử dụng cho mục đích học tập và nghiên cứu**
- **KHÔNG sử dụng trên hệ thống không được phép**
- Keylogger có thể bị phát hiện bởi antivirus
- Cần quyền Administrator cho một số tính năng (Registry, Process management)
- Dữ liệu truyền qua mạng KHÔNG được mã hóa

## Khắc phục sự cố

### Lỗi biên dịch
- Đảm bảo đã cài đặt MinGW-w64 đúng cách
- Kiểm tra PATH environment variable
- Dùng PowerShell hoặc CMD, không dùng Git Bash

### Server không khởi động
- Kiểm tra port 5656 có đang được sử dụng không
- Chạy với quyền Administrator
- Tắt Firewall hoặc cho phép port 5656

### Client không kết nối được
- Kiểm tra địa chỉ IP của server
- Đảm bảo server đã chạy trước
- Kiểm tra firewall trên cả 2 máy

### Keylogger không hoạt động
- Chạy server với quyền Administrator
- Một số phần mềm bảo mật có thể chặn Windows Hook

## Khác biệt so với phiên bản C#

1. **Giao diện**: 
   - C#: Windows Forms (GUI)
   - C++: Console-based (text UI)

2. **Thread handling**:
   - C#: Thread.Suspend/Resume
   - C++: Windows Hook trực tiếp

3. **Networking**:
   - C#: NetworkStream, StreamReader/Writer
   - C++: Raw sockets với WinSock2

4. **Memory management**:
   - C#: Automatic garbage collection
   - C++: Manual memory management với RAII

## Giấy phép

Dự án này chỉ dành cho mục đích giáo dục. Tác giả không chịu trách nhiệm cho bất kỳ việc sử dụng sai mục đích nào.

## Tác giả

Chuyển đổi từ phiên bản C# sang C++ bởi GitHub Copilot

---

**HẾT**
