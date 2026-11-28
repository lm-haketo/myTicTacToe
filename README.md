# Cờ Caro (Gomoku 12×12)

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![SFML](https://img.shields.io/badge/SFML-2.6.1-green.svg)
![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)
![CI](https://github.com/lm-haketo/myTicTacToe/actions/workflows/ci.yml/badge.svg)
[![Release](https://img.shields.io/github/v/release/lm-haketo/myTicTacToe?label=Release&logo=github)](https://github.com/lm-haketo/myTicTacToe/releases/latest)
[![Download EXE](https://img.shields.io/badge/Download-CoCaro__Setup.exe-2ea44f?logo=windows)](https://github.com/lm-haketo/myTicTacToe/releases/latest/download/CoCaro_Setup.exe)

Trò chơi **Cờ Caro (Gomoku)** trên bàn cờ **12×12** viết bằng **C++17** và thư viện đồ họa/âm thanh **SFML 2.6.1**, hỗ trợ chơi 2 người (PvP) và đấu với máy (PvE) với 4 cấp độ AI.

---

## Tải về & Cài đặt (Windows — không cần build)

1. **Bộ cài đặt `.exe` (Khuyên dùng)**:
   - Tải trực tiếp từ GitHub Releases: **[CoCaro_Setup.exe](https://github.com/lm-haketo/myTicTacToe/releases/latest/download/CoCaro_Setup.exe)** (hoặc xem tất cả phiên bản tại [Releases](https://github.com/lm-haketo/myTicTacToe/releases/latest)).
   - Mở `CoCaro_Setup.exe` để cài đặt tự động vào `%LOCALAPPDATA%\Programs\CoCaro`, tạo shortcut trên Desktop, Start Menu và trình gỡ cài đặt.
   - Hỗ trợ cài đặt không cần tương tác (silent) qua dòng lệnh: `CoCaro_Setup.exe /S`
2. **Gói Portable `.zip` (Giải nén chạy ngay)**:
   - Tải gói `CoCaro-v1.0.0-win64-portable.zip` tại [GitHub Releases](https://github.com/lm-haketo/myTicTacToe/releases/latest), giải nén và chạy `co_caro.exe`.
3. **Cài đặt qua Package (Scoop / GitHub Packages)**:
   - **Scoop CLI**:
     ```powershell
     scoop install https://raw.githubusercontent.com/lm-haketo/myTicTacToe/main/installer/co-caro.json
     ```
   - **GitHub Packages (`NuGet`)**: Xem gói `CoCaro` tại [Packages](https://github.com/lm-haketo/myTicTacToe/pkgs/nuget/CoCaro).
4. **Chạy trực tiếp từ source repo**: Mở thư mục [x64/Release/](x64/Release/) và chạy `co_caro.exe` (đã đóng gói sẵn đầy đủ DLL và `assets/`).

---

## Tính năng nổi bật

- **2 chế độ chơi**:
  - **Singleplayer (PvE)**: Đấu với AI gồm 4 cấp độ (`EASY`, `NORMAL`, `HARD`, `HARDCORE`).
  - **Multiplayer (PvP)**: 2 người chơi trên cùng một máy.
- **Thể thức thi đấu (Match Format)**: Hỗ trợ `BO1` (1 ván), `BO3` (Chạm 2), và `BO5` (Chạm 3).
- **Oẳn tù tì (Rock–Paper–Scissors)**: Phân định quyền đi trước khi vào trận PvE.
- **Hỗ trợ trong trận**: Hoàn tác nước đi (`Undo`, tối đa 3 lần/người), gợi ý nước đi (`Hint`), đếm thời gian mỗi lượt (30s) và tổng thời gian trận đấu.
- **Lưu & Tải ván đấu (Save / Load)**: Lưu trạng thái bàn cờ, điểm series và thời gian vào thư mục `saves/` với hộp thoại xác nhận ghi đè.
- **Giao diện & Âm thanh**: Chuyển đổi giao diện **Light / Dark Theme**, bật/tắt nhạc nền (BGM) và hiệu ứng âm thanh (SFX), màn hình hướng dẫn (`How to Play`).

---

## Điều khiển

| Chế độ / Trạng thái | Thao tác | Chức năng |
| --- | --- | --- |
| **PvP — Người chơi 1 (X)** | `W A S D` / Phím mũi tên | Di chuyển con trỏ trên bàn cờ |
| **PvP — Người chơi 1 (X)** | `Space` hoặc `Enter` | Đánh quân `X` tại ô đang chọn |
| **PvP — Người chơi 2 (O)** | Chuột trái | Click trực tiếp vào ô muốn đánh quân `O` |
| **PvE — Người chơi** | Chuột trái hoặc `WASD` + `Space`/`Enter` | Đánh quân tại ô mong muốn |
| **Chung** | `Esc` | Mở Cài đặt (trong trận) / Quay lại màn hình trước |

---

## Cấu trúc thư mục

```text
co_caro_sol/
├── .github/workflows/
│   ├── ci.yml                     # GitHub Actions: build CMake & chạy CTest
│   └── release.yml                # GitHub Actions: đóng gói .exe, .zip & phát hành Release/Packages
├── co_caro/                       # Thư mục mã nguồn chính của project
│   ├── assets/                    # Tài nguyên game (âm thanh, hình nền, font, texture)
│   ├── include/
│   │   ├── core/                  # Logic cốt lõi (Board, AI, MatchManager, Constants)
│   │   ├── game/                  # Vòng lặp và trạng thái chính của Game
│   │   ├── ui/                    # Các thành phần UI (Button, ToggleSwitch, HelpScreen)
│   │   └── utils/                 # Tiện ích định vị thư mục assets/ và saves/
│   ├── resources/                 # Icon ứng dụng Windows (icon.rc, logo.ico)
│   ├── src/                       # Mã nguồn triển khai tương ứng với include/
│   ├── tests/unit/                # Unit tests cho phần core (không phụ thuộc SFML)
│   └── co_caro.vcxproj            # Project file cho Visual Studio
├── installer/                     # Bộ cài đặt Windows & cấu hình package
│   ├── nuget/CoCaro.csproj        # Đóng gói NuGet lên GitHub Packages
│   ├── CoCaro_Setup.exe           # File cài đặt Windows đóng gói sẵn
│   ├── build_installer.ps1        # Script đóng gói CoCaro_Setup.exe & bản Portable .zip
│   ├── co-caro.json               # Manifest cài đặt qua Scoop CLI
│   └── co_caro.iss                # Script tùy chọn cho Inno Setup 6
├── x64/Release/                   # Bản build Release chạy trực tiếp (EXE, DLLs, assets/)
├── CMakeLists.txt                 # Cấu hình build & CPack đa nền tảng với CMake
├── co_caro_sol.sln                # Visual Studio Solution
└── README.md
```

---

## Hướng dẫn Build & Chạy

### Cách 1: Dùng Visual Studio (`co_caro_sol.sln`)

1. Tải **SFML 2.6.1** (64-bit Visual C++) và giải nén vào `lib/SFML-2.6.1/` (sao cho tồn tại `lib/SFML-2.6.1/include` và `lib/SFML-2.6.1/lib`).
2. Mở file `co_caro_sol.sln` bằng Visual Studio.
3. Chọn cấu hình `Release | x64` (xuất thẳng ra `x64/Release/` kèm đầy đủ DLL và `assets/`) hoặc `Debug | x64` (xuất ra `build/bin/Debug/`), rồi nhấn **Build & Run (`F5`)**.
4. Nếu muốn đóng gói lại file cài đặt `installer/CoCaro_Setup.exe` sau khi sửa code và build `Release | x64`, chạy:
   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\installer\build_installer.ps1
   ```

### Cách 2: Dùng CMake (Tự động tải SFML 2.6.1 nếu máy chưa có)

Yêu cầu: **CMake >= 3.21** và trình biên dịch hỗ trợ **C++17** (MSVC / Visual Studio 2022+, GCC, hoặc Clang).

```powershell
# 1. Cấu hình project (tự dùng lib/SFML-2.6.1 nếu có, hoặc tự tải từ GitHub)
cmake -B build "-DCMAKE_POLICY_VERSION_MINIMUM=3.5"

# 2. Biên dịch ở chế độ Release
cmake --build build --config Release --parallel

# 3. Chạy game
.\build\Release\co_caro.exe

# 4. (Tùy chọn) Đóng gói thư mục chạy độc lập hoặc file nén Portable (.zip)
cmake --install build --config Release --component CoCaroRuntime --prefix dist\CoCaro
cpack --config build\CPackConfig.cmake -C Release -B dist
```

---

## Chạy Unit Tests

Các bài kiểm thử phần lõi (`Board`, `AI`, `MatchManager`) được viết độc lập với SFML và tích hợp sẵn vào **CTest**:

```powershell
ctest --test-dir build -C Release --output-on-failure
```

---

## Giấy phép

Phát hành theo giấy phép [MIT License](LICENSE).
