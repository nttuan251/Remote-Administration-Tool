# 🚀 HƯỚNG DẪN NHANH - RAT WEB CLIENT

## Bước 1: Cài đặt Node.js
1. Tải Node.js tại: https://nodejs.org/ (chọn LTS version)
2. Chạy installer, nhấn Next cho đến khi hoàn tất
3. Mở PowerShell mới và kiểm tra:
   ```powershell
   node --version
   npm --version
   ```

## Bước 2: Cài đặt Web Client
```powershell
cd web_client
npm install
```
Hoặc chạy: `web_client\setup.bat`

## Bước 3: Khởi động hệ thống

### Cách 1: Sử dụng script tự động (Khuyến nghị)
Chạy file: `start_system.bat`
- Chọn option 4 (Setup) lần đầu tiên
- Sau đó chọn option 3 (Start BOTH)

### Cách 2: Khởi động thủ công

**Terminal 1 - RAT Server:**
```powershell
cd server
.\server.exe
```

**Terminal 2 - Web Controller:**
```powershell
cd web_client
npm start
```

## Bước 4: Truy cập Web Interface

### Trên cùng máy:
```
http://localhost:8080
```

### Từ máy/điện thoại khác:
1. Tìm IP của máy chạy Web Server:
   ```powershell
   ipconfig
   ```
2. Truy cập: `http://192.168.x.x:8080`

## Bước 5: Sử dụng

1. Mở browser, vào `http://localhost:8080`
2. Nhập IP của máy chạy RAT Server (127.0.0.1 nếu cùng máy)
3. Nhấn "Kết nối"
4. Chọn chức năng từ menu bên trái
5. Bắt đầu điều khiển!

## 📱 Điều khiển từ điện thoại

1. Đảm bảo điện thoại và máy chủ cùng mạng WiFi
2. Tìm IP của máy chủ (dùng `ipconfig`)
3. Mở browser trên điện thoại
4. Truy cập: `http://<IP-máy-chủ>:8080`
5. Sử dụng như bình thường!

## ⚠️ Troubleshooting

### Port 8080 đã được sử dụng
```powershell
# Tìm và kill process
netstat -ano | findstr :8080
taskkill /PID <PID> /F
```

### Không kết nối được từ máy khác
```powershell
# Mở port trong firewall
netsh advfirewall firewall add rule name="RAT Web" dir=in action=allow protocol=TCP localport=8080
```

### Web Server không kết nối được RAT Server
- Kiểm tra RAT Server đang chạy
- Kiểm tra IP address đúng chưa
- Thử với 127.0.0.1 nếu cùng máy

## 📖 Tài liệu chi tiết

Xem file `web_client/README.md` để biết thêm chi tiết

## 🎯 Tóm tắt kiến trúc

```
Browser <-WebSocket-> Node.js Server <-TCP/IP-> RAT Server C++
(8080)                   (proxy)              (5656)
```

- **Browser**: Giao diện điều khiển
- **Node.js**: Cầu nối WebSocket ↔ TCP
- **RAT Server**: Thực thi lệnh trên máy đích

---
**Have fun! 🎉**
