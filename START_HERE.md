# 🚀 HƯỚNG DẪN CHẠY HOÀN CHỈNH TỪ ĐẦU

## ✅ Bước 1: Cài đặt Công cụ cần thiết

### 1.1. Cài đặt MinGW (Compiler C++)

**Tải MSYS2:**
1. Vào: https://www.msys2.org/
2. Tải file installer và chạy
3. Cài đặt vào `C:\msys64`

**Cài GCC Compiler:**
1. Mở **MSYS2 MSYS** từ Start Menu
2. Chạy lệnh:
```bash
pacman -Syu
```
3. Đóng và mở lại MSYS2, chạy tiếp:
```bash
pacman -S mingw-w64-x86_64-gcc
```

**Thêm vào PATH:**
1. Nhấn Windows + R → gõ `sysdm.cpl` → Enter
2. Tab **Advanced** → **Environment Variables**
3. Chọn **Path** trong System variables → **Edit**
4. Nhấn **New** → Thêm: `C:\msys64\mingw64\bin`
5. OK tất cả

**Kiểm tra:**
```cmd
g++ --version
```

### 1.2. Cài đặt Node.js (Cho Web Client)

1. Tải từ: https://nodejs.org/ (LTS version)
2. Cài đặt (Next → Next → Finish)
3. Kiểm tra:
```cmd
node --version
npm --version
```

## ✅ Bước 2: Build Server và Client

**Mở CMD/PowerShell** tại thư mục dự án:
```cmd
cd C:\Users\thanh\Downloads\mmt-doan1-master\mmt-doan1-master\Source_CPP
```

**Build Server:**
```cmd
cd server
.\build.bat
cd ..
```

Phải thấy: **Build successful! server.exe has been created.**

**Build Client (Optional - nếu muốn dùng console):**
```cmd
cd client
.\build.bat
cd ..
```

## ✅ Bước 3: Setup Web Client

```cmd
cd web_client
npm install
cd ..
```

Đợi cài đặt xong (có thể mất 1-2 phút).

## ✅ Bước 4: Mở Firewall (Quan trọng!)

**Chạy với quyền Administrator:**
```cmd
netsh advfirewall firewall add rule name="RAT Server Port" dir=in action=allow protocol=TCP localport=5656
netsh advfirewall firewall add rule name="RAT Web Port" dir=in action=allow protocol=TCP localport=8080
```

Hoặc chạy:
```cmd
.\configure_firewall.bat
```

## ✅ Bước 5: Khởi động Hệ thống

### Cách 1: Tự động (Khuyến nghị)

```cmd
.\start_system.bat
```
Chọn **option 3** (Start BOTH)

### Cách 2: Thủ công

**Terminal 1 - RAT Server:**
```cmd
cd server
.\server.exe
```
Phải thấy: `Server started on port 5656`

**Terminal 2 - Web Controller:**
```cmd
cd web_client
npm start
```
Phải thấy:
```
Network Access: http://192.168.1.XX:8080
>>> http://192.168.1.XX:8080 <<<
```

## ✅ Bước 6: Sử dụng

### 6.1. Trên máy tính

Mở browser → `http://localhost:8080`

### 6.2. Từ điện thoại/tablet

1. Đảm bảo **cùng WiFi** với máy tính
2. Tìm IP máy tính:
```cmd
ipconfig | findstr IPv4
```
Ví dụ: `192.168.1.61`

3. Mở browser trên điện thoại → `http://192.168.1.61:8080`

### 6.3. Kết nối đến Server

1. Trên web interface
2. Ô **"IP Address của RAT Server"** → nhập `127.0.0.1`
3. Nhấn **"Kết nối"**
4. Đợi status chuyển sang **"Connected"**

## ✅ Bước 7: Sử dụng các chức năng

### 🔐 Keylogger
1. Chọn **Keylogger** từ menu trái
2. Nhấn **"Bắt đầu"**
3. Gõ phím trên máy tính
4. Nhấn **"Xem Logs"** để xem
5. Nhấn **"Dừng"** khi xong

### 📊 Process Manager
1. Chọn **Process Manager**
2. Nhấn **"Xem danh sách"**
3. Đợi load (có thể 5-10 giây)
4. Kill: Nhập PID và nhấn OK
5. Start: Nhập tên (vd: `notepad`, `calc`)

### 🖥️ Application Manager
1. Chọn **Application Manager**
2. Tương tự Process Manager
3. Chỉ hiện các app có cửa sổ

### 📝 Registry Editor
1. Chọn **Registry Editor**
2. Tab **Get Value**:
   - Path: `HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion`
   - Value: `ProgramFilesDir`
   - Nhấn **Lấy giá trị**

### 📷 Screenshot
1. Chọn **Screenshot**
2. Nhấn **"Chụp màn hình"**
3. Đợi ảnh hiển thị
4. Nhấn **"Tải xuống"** để lưu

### ⚠️ Shutdown
1. Chọn **Shutdown**
2. Đọc cảnh báo
3. Xác nhận 2 lần
4. Máy sẽ tắt

## 🔧 Troubleshooting

### Lỗi: Build failed
→ Kiểm tra MinGW đã cài và thêm vào PATH chưa
```cmd
g++ --version
```

### Lỗi: npm install failed
→ Kiểm tra Node.js:
```cmd
node --version
```

### Web không kết nối được từ điện thoại
→ Mở firewall:
```cmd
netsh advfirewall firewall add rule name="RAT Web" dir=in action=allow protocol=TCP localport=8080
```

### Server không phản hồi
→ Restart cả 2:
1. Ctrl + C trong cả 2 terminal
2. Chạy lại `.\start_system.bat`

### Process Manager bị treo
→ Đợi 10-15 giây, danh sách process rất dài

## 📝 Checklist nhanh

- [ ] Cài MinGW + thêm vào PATH
- [ ] Cài Node.js
- [ ] Build server.exe thành công
- [ ] Setup web_client (npm install)
- [ ] Mở firewall port 5656 và 8080
- [ ] Server chạy (port 5656)
- [ ] Web chạy (port 8080)
- [ ] Mở được web trên browser
- [ ] Kết nối thành công
- [ ] Test các chức năng

## 🎯 Các lệnh tóm tắt

```cmd
# Build
cd server && .\build.bat && cd ..

# Setup Web
cd web_client && npm install && cd ..

# Firewall
.\configure_firewall.bat

# Chạy
.\start_system.bat
```

## 📱 Địa chỉ quan trọng

- **Localhost:** `http://localhost:8080`
- **LAN:** `http://192.168.1.XX:8080` (thay bằng IP của bạn)
- **Server IP:** `127.0.0.1` (nếu cùng máy)

---

**Chúc bạn thành công! 🎉**

Nếu gặp vấn đề, xem:
- [BUILD_GUIDE.md](BUILD_GUIDE.md) - Chi tiết về build
- [web_client/README.md](web_client/README.md) - Chi tiết về Web Client
- [QUICKSTART.md](QUICKSTART.md) - Quick reference
