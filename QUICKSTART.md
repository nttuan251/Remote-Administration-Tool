# 🚀 QUICK START - RAT System

## Bước 1️⃣: Setup hệ thống (Chỉ làm 1 lần)

Chạy script setup tự động:
```powershell
.\setup_complete.bat
```

Script này sẽ:
- ✅ Kiểm tra compiler (MinGW)
- ✅ Build server và client C++
- ✅ Kiểm tra Node.js
- ✅ Setup Web Client

**HOẶC** làm thủ công:

1. **Cài đặt MinGW**: https://www.msys2.org/
2. **Build C++**:
   ```powershell
   .\build_all.bat
   ```
3. **Cài Node.js**: https://nodejs.org/
4. **Setup Web**:
   ```powershell
   cd web_client
   npm install
   ```

## Bước 2️⃣: Chạy hệ thống

### Cách đơn giản nhất:
```powershell
.\start_system.bat
```
Chọn option 3 (Start BOTH)

### Hoặc chạy thủ công:

**Terminal 1 - Server:**
```powershell
cd server
.\server.exe
```

**Terminal 2 - Web:**
```powershell
cd web_client
npm start
```

## Bước 3️⃣: Sử dụng

1. Mở browser: `http://localhost:8080`
2. Nhập IP server (127.0.0.1 nếu cùng máy)
3. Nhấn "Kết nối"
4. Chọn chức năng và điều khiển!

## 📱 Từ điện thoại/máy khác

1. Tìm IP máy chủ:
   ```powershell
   ipconfig
   ```
2. Mở browser trên điện thoại
3. Vào: `http://192.168.x.x:8080`

## ⚠️ Lỗi thường gặp

### "server.exe không tồn tại"
➡️ Chạy: `.\build_all.bat`

### "g++ không tìm thấy"
➡️ Cài MinGW và thêm vào PATH

### "node không tìm thấy"
➡️ Cài Node.js từ nodejs.org

### "npm install lỗi"
➡️ Xóa `web_client\node_modules` và chạy lại

### Port 8080 đã dùng
➡️ Kill process: `netstat -ano | findstr :8080`

## 📚 Tài liệu đầy đủ

- [BUILD_GUIDE.md](BUILD_GUIDE.md) - Hướng dẫn build chi tiết
- [README.md](README.md) - Tài liệu chính
- [web_client/README.md](web_client/README.md) - Hướng dẫn Web Client
- [web_client/QUICKSTART.md](web_client/QUICKSTART.md) - Quick start Web

## 🎯 Tóm tắt các file script

| File | Chức năng |
|------|-----------|
| `setup_complete.bat` | Setup toàn bộ hệ thống (1 lần) |
| `build_all.bat` | Build server + client |
| `start_system.bat` | Khởi động hệ thống |
| `server/build.bat` | Build riêng server |
| `client/build.bat` | Build riêng client |
| `web_client/setup.bat` | Setup riêng web client |
| `configure_firewall.bat` | Mở port firewall |

## 💡 Tips

✨ Lần đầu chạy: `setup_complete.bat` → `start_system.bat` → Done!  
✨ Lần sau: `start_system.bat` → Chọn option 3  
✨ Chỉ build lại C++: `build_all.bat`  
✨ Web Client tiện hơn Console Client!  
✨ Điều khiển từ điện thoại cũng được!  

---
**Have fun! 🎉**
