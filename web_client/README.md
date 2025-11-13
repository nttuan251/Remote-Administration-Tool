# RAT Web Controller

Giao diện web hiện đại để điều khiển Remote Administration Tool (RAT) qua trình duyệt web, sử dụng WebSocket để giao tiếp.

## 🎯 Tính năng

### Web Interface
- ✨ Giao diện hiện đại, responsive
- 🌐 Truy cập từ bất kỳ thiết bị nào trong LAN
- 📱 Hỗ trợ mobile và tablet
- 🎨 Dark theme chuyên nghiệp
- 📊 Console log theo dõi hoạt động real-time

### Chức năng điều khiển
1. **Keylogger** - Ghi lại các phím người dùng nhấn
2. **Process Manager** - Quản lý processes
3. **Application Manager** - Quản lý ứng dụng có giao diện
4. **Registry Editor** - Thao tác với Windows Registry
5. **Screenshot** - Chụp và tải ảnh màn hình
6. **Shutdown** - Tắt máy từ xa

## 🏗️ Kiến trúc

```
┌─────────────┐         ┌──────────────┐         ┌─────────────┐
│  Browser    │ WebSocket│  Node.js     │  TCP/IP │  RAT Server │
│  (Client)   │<-------->│  Proxy       │<------->│  (C++)      │
│             │   Port   │  Server      │  Port   │             │
│             │   8080   │              │  5656   │             │
└─────────────┘         └──────────────┘         └─────────────┘
```

### Cách hoạt động:
1. **Web Client** (browser) kết nối với **Node.js Server** qua WebSocket (port 8080)
2. **Node.js Server** làm proxy, chuyển tiếp lệnh đến **RAT Server C++** (port 5656)
3. **RAT Server** thực thi lệnh và gửi kết quả về
4. **Node.js Server** chuyển kết quả về **Web Client**

## 📋 Yêu cầu

### Cài đặt Node.js
1. Tải Node.js từ: https://nodejs.org/ (LTS version)
2. Chạy installer và làm theo hướng dẫn
3. Kiểm tra cài đặt:
```powershell
node --version
npm --version
```

## 🚀 Cài đặt và chạy

### 1. Cài đặt dependencies
```powershell
cd web_client
npm install
```

### 2. Khởi động Web Server
```powershell
npm start
```

Server sẽ chạy tại: `http://localhost:8080`

### 3. Khởi động RAT Server (trên máy đích)
```powershell
cd ..\server
.\server.exe
```

RAT Server sẽ lắng nghe trên port 5656.

### 4. Truy cập Web Interface

#### Trên cùng một máy:
Mở browser và truy cập: `http://localhost:8080`

#### Từ máy khác trong LAN:
1. Tìm địa chỉ IP của máy chạy Web Server:
```powershell
ipconfig
```
Tìm dòng "IPv4 Address" (ví dụ: 192.168.1.100)

2. Từ máy khác, mở browser và truy cập:
```
http://192.168.1.100:8080
```

## 📖 Hướng dẫn sử dụng

### Kết nối đến máy đích

1. **Khởi động RAT Server** trên máy đích (máy cần điều khiển)
2. **Mở Web Interface** trên trình duyệt
3. **Nhập IP của máy đích** vào ô "IP Address" (ví dụ: 192.168.1.50)
4. **Nhấn "Kết nối"**
5. Khi kết nối thành công, các chức năng sẽ được kích hoạt

### Sử dụng các chức năng

#### 🔐 Keylogger
1. Chọn "Keylogger" từ menu bên trái
2. Nhấn "Bắt đầu" để bắt đầu ghi phím
3. Nhấn "Xem Logs" để xem các phím đã ghi
4. Nhấn "Dừng" để dừng keylogger
5. Nhấn "Xóa" để xóa logs hiện tại

#### 📊 Process Manager
1. Chọn "Process Manager"
2. Nhấn "Xem danh sách" để xem tất cả processes
3. Nhấn "Kill Process" và nhập PID để kết thúc process
4. Nhấn "Start Process" và nhập tên để khởi động process mới

#### 🖥️ Application Manager
1. Chọn "Application Manager"
2. Tương tự Process Manager nhưng chỉ hiển thị ứng dụng có cửa sổ

#### 📝 Registry Editor
1. Chọn "Registry Editor"
2. Chọn tab tương ứng với thao tác muốn thực hiện:
   - **Get Value**: Lấy giá trị từ registry
   - **Set Value**: Ghi giá trị vào registry
   - **Delete Value**: Xóa giá trị
   - **Create Key**: Tạo key mới
   - **Delete Key**: Xóa key

**Ví dụ Get Value:**
- Path: `HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion`
- Value Name: `ProgramFilesDir`

#### 📷 Screenshot
1. Chọn "Screenshot"
2. Nhấn "Chụp màn hình"
3. Đợi ảnh được hiển thị
4. Nhấn "Tải xuống" để lưu ảnh về máy

#### ⚠️ Shutdown
1. Chọn "Shutdown"
2. Đọc cảnh báo
3. Nhấn "Xác nhận Shutdown"
4. Xác nhận 2 lần để tắt máy từ xa

## 🌐 Truy cập từ thiết bị khác

### Điều khiển từ điện thoại/tablet
1. Đảm bảo thiết bị và máy chạy Web Server cùng mạng WiFi
2. Mở browser trên điện thoại
3. Truy cập: `http://<IP-của-Web-Server>:8080`
4. Sử dụng bình thường

### Ví dụ kịch bản sử dụng

**Kịch bản 1: Điều khiển 1 máy từ laptop**
```
Laptop (Web Browser) → Web Server (Laptop) → RAT Server (PC cần điều khiển)
```

**Kịch bản 2: Điều khiển nhiều máy từ điện thoại**
```
Phone (Browser) → Web Server (PC1) → RAT Server (PC2, PC3, PC4...)
```

## 🔧 Cấu hình nâng cao

### Thay đổi port Web Server
Mở file `server.js` và sửa dòng:
```javascript
const PORT = 8080;  // Đổi thành port khác nếu muốn
```

### Cho phép truy cập từ internet (Không khuyến khích)
1. Mở port 8080 trên router (Port Forwarding)
2. Truy cập qua IP public của router
3. **LỜI KHUYÊN**: Chỉ làm điều này nếu bạn hiểu rõ về bảo mật!

## 📁 Cấu trúc thư mục

```
web_client/
├── server.js           # Node.js WebSocket server
├── package.json        # Dependencies
├── public/
│   ├── index.html     # Web interface
│   ├── styles.css     # Styling
│   └── app.js         # Client-side JavaScript
└── README.md          # File này
```

## 🛠️ Phát triển

### Chạy với auto-reload (Development mode)
```powershell
npm run dev
```

### Debug WebSocket
Mở Developer Tools trong browser (F12) và xem tab Console để theo dõi WebSocket messages.

## 🐛 Khắc phục sự cố

### Lỗi: EADDRINUSE (Port đã được sử dụng)
```powershell
# Tìm process đang dùng port 8080
netstat -ano | findstr :8080

# Kill process (thay <PID> bằng số hiển thị)
taskkill /PID <PID> /F
```

### Không kết nối được từ thiết bị khác
1. Kiểm tra firewall:
```powershell
# Mở port 8080 trong Windows Firewall
netsh advfirewall firewall add rule name="Web RAT Server" dir=in action=allow protocol=TCP localport=8080
```

2. Kiểm tra IP:
```powershell
ipconfig
# Đảm bảo dùng đúng IPv4 address
```

### Web Server không kết nối được với RAT Server
1. Đảm bảo RAT Server đang chạy
2. Kiểm tra địa chỉ IP đúng
3. Kiểm tra port 5656 không bị chặn
4. Thử với `127.0.0.1` nếu cùng máy

### Browser hiển thị "WebSocket connection closed"
1. Restart Web Server
2. Refresh browser (Ctrl + F5)
3. Kiểm tra console log để xem lỗi chi tiết

## ⚠️ Cảnh báo bảo mật

**QUAN TRỌNG:**
- ✋ Chỉ sử dụng trong môi trường kiểm soát
- 🔒 Dữ liệu KHÔNG được mã hóa
- 🚫 KHÔNG sử dụng trên mạng công cộng
- 👨‍💻 Chỉ để học tập và nghiên cứu
- ⚖️ Tuân thủ pháp luật về an ninh mạng

## 📝 Ghi chú

### Ưu điểm của Web Client
- ✅ Không cần cài đặt client application
- ✅ Truy cập từ bất kỳ thiết bị nào có browser
- ✅ Giao diện hiện đại, dễ sử dụng
- ✅ Hỗ trợ mobile devices
- ✅ Dễ dàng mở rộng thêm tính năng

### So với Client Console C++
- **Web Client**: Tiện lợi, đa nền tảng, giao diện đẹp
- **Console Client**: Nhẹ hơn, không cần Node.js, chạy native

## 🤝 Đóng góp

Đây là dự án học tập. Nếu có ý tưởng cải thiện:
1. Fork repository
2. Tạo feature branch
3. Commit changes
4. Push và tạo Pull Request

## 📜 License

MIT License - Chỉ dành cho mục đích giáo dục

---

**Phát triển bởi:** RAT Project Team  
**Version:** 1.0.0  
**Last Updated:** November 2025
