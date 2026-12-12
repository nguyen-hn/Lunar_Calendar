# Lunar Calendar (Lịch Âm Dương Việt Nam)

[Tiếng Việt](#tiếng-việt) | [English](#english)

---

## Tiếng Việt

Thư viện và bộ ứng dụng đa nền tảng tính toán, chuyển đổi và hiển thị **Lịch Âm Dương Việt Nam** được viết bằng C++ hiện đại, chia sẻ cùng một lõi tính toán cho cả **CLI**, **TUI (Terminal UI)** và **WebAssembly (Web)**.

### Tính năng chính

* **Lõi tính toán C++ thống nhất (`lunar`):**
  * Chuyển đổi hai chiều giữa Dương lịch và Âm lịch (múi giờ chuẩn Việt Nam `UTC+7` hoặc tùy chỉnh).
  * Xử lý tháng nhuận Âm lịch, số ngày trong tháng, số tuần trong năm (ISO-8601).
  * Dựng lưới lịch theo tháng (`lunar::build_month_grid`) trả về cấu trúc `std::vector<WeekRow>` hỗ trợ cấu hình ngày bắt đầu tuần (`WeekStart::Monday` hoặc `WeekStart::Sunday`).
  * Hỗ trợ đa ngôn ngữ (`vi` / `en`) khi định dạng hiển thị.

* **Terminal UI (`lunar-tui`):**
  * Xây dựng bằng [FTXUI](https://github.com/ArthurSonzogni/FTXUI).
  * Lưới lịch trực quan hiển thị đồng thời ngày Dương, ngày Âm, đánh dấu hôm nay, ngày đang chọn, cuối tuần và tháng nhuận.
  * Điều hướng mượt mà bằng bàn phím (Vim-style `h/j/k/l`, phím mũi tên, `PageUp`/`PageDown`, nhảy nhanh về hôm nay `t`, hộp thoại nhảy tới ngày bất kỳ `g`) và hỗ trợ click chuột trực tiếp vào từng ô ngày.

* **CLI (`lunar-cli`):**
  * Tra cứu nhanh thông tin ngày Âm/Dương và in lưới lịch tháng ngay trên terminal.

* **WebAssembly & Web App (`wasm`):**
  * Biên dịch lõi C++ sang WebAssembly qua Emscripten (`createLunarModule`).
  * Giao diện web tương tác với bảng lịch tháng, chọn ngày trực tiếp (`<input type="date">`), chuyển đổi ngôn ngữ (`vi`/`en`) và đồng bộ dữ liệu trực tiếp từ lõi C++.

### Cấu trúc thư mục

```text
lunar_lib/
├── include/lunar/      # Header public của thư viện lõi (types, calendar, grid, astro, format...)
├── src/                # Mã nguồn cài đặt thuật toán lịch Âm Dương & dựng lưới tháng
├── apps/               # Các ứng dụng native (CLI và TUI sử dụng FTXUI)
├── wasm/               # Emscripten bindings (binding.cpp) và giao diện Web (web/index.html)
└── CMakeLists.txt      # Cấu hình build CMake
```

### Hướng dẫn Build

#### 1. Build Native (Thư viện lõi, CLI & TUI)

**Yêu cầu:**
* Trình biên dịch hỗ trợ C++17 trở lên (GCC / Clang)
* CMake >= 3.16
* Thư viện **FTXUI** (cài đặt qua package manager hệ thống hoặc FetchContent trong CMake)

**Build bản Release:**
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

**Build bản Debug (kèm symbol cho `gdb` / AddressSanitizer):**
```bash
cmake -S . -B build-dbg -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG="-g -O0"
cmake --build build-dbg -j
```

**Chạy ứng dụng TUI:**
```bash
./build/apps/lunar-tui
```

#### 2. Build WebAssembly (Web App)

**Yêu cầu:**
* [Emscripten SDK (`emsdk`)](https://emscripten.org/docs/getting_started/downloads.html) đã kích hoạt trong môi trường (`emcmake`, `em++`).

```bash
emcmake cmake -S wasm -B build-wasm -DCMAKE_BUILD_TYPE=Release
cmake --build build-wasm -j
```

Sau khi build xong, thư mục đầu ra sẽ chứa `lunar_app.js`, `lunar_app.wasm` và `index.html`. Chạy một HTTP server tĩnh để mở trên trình duyệt:
```bash
python3 -m http.server 8080 -d build-wasm
```

Truy cập `http://localhost:8080` để sử dụng.

### Phím tắt trên `lunar-tui`

| Phím / Thao tác | Chức năng |
| :--- | :--- |
| `←` `↓` `↑` `→` hoặc `h` `j` `k` `l` | Di chuyển sang ngày trước/sau hoặc tuần trước/sau |
| `PageUp` / `[` | Lùi về tháng trước |
| `PageDown` / `]` | Tiến tới tháng sau |
| `g` | Mở hộp thoại nhảy tới ngày cụ thể (`YYYY-MM-DD`) |
| `t` | Quay về ngày hôm nay |
| `Click chuột trái` | Chọn trực tiếp ô ngày trên lưới lịch |
| `q` hoặc `Esc` | Đóng hộp thoại / Thoát chương trình |

### Định hướng phát triển tiếp theo

* Hiển thị danh sách ngày lễ, Tết cổ truyền Việt Nam và ngày kỷ niệm trên cả TUI và Web.
* Bổ sung thông tin Can Chi (ngày, tháng, năm), giờ Hoàng Đạo và 24 Tiết khí vào khung chi tiết.
* Tùy chọn chuyển đổi ngày bắt đầu tuần (Thứ 2 hoặc Chủ nhật) trực tiếp trên giao diện TUI và Web.

---

## English

A cross-platform **Vietnamese Lunisolar Calendar** library and application suite written in modern C++, sharing a single core engine across **CLI**, **TUI (Terminal UI)**, and **WebAssembly (Web)**.

### Key Features

* **Unified C++ Core Engine (`lunar`):**
  * Bidirectional conversion between Gregorian (Solar) and Vietnamese Lunar calendars (defaults to Vietnam Standard Time `UTC+7` or custom timezone offsets).
  * Handles lunar leap months, month lengths, and ISO-8601 week numbering.
  * Generates monthly calendar grids (`lunar::build_month_grid`) returning a structured `std::vector<WeekRow>` with configurable week start days (`WeekStart::Monday` or `WeekStart::Sunday`).
  * Built-in localization support (`vi` / `en`) for formatted date outputs.

* **Terminal UI (`lunar-tui`):**
  * Built with [FTXUI](https://github.com/ArthurSonzogni/FTXUI).
  * Clean monthly grid displaying both solar and lunar dates, highlighting today, the selected date, weekends, and leap months.
  * Smooth keyboard navigation (Vim-style `h/j/k/l`, arrow keys, `PageUp`/`PageDown`, quick jump to today `t`, and a go-to-date modal dialog `g`) alongside direct mouse click selection.

* **CLI (`lunar-cli`):**
  * Quickly query solar/lunar date details and print monthly calendar grids directly in the terminal.

* **WebAssembly & Web App (`wasm`):**
  * Compiles the C++ core engine to WebAssembly via Emscripten (`createLunarModule`).
  * Interactive web frontend featuring a monthly calendar table, native date picker (`<input type="date">`), live language switching (`vi`/`en`), and direct data synchronization with the C++ core.

### Project Structure

```text
lunar_lib/
├── include/lunar/      # Public headers for the core library (types, calendar, grid, astro, format...)
├── src/                # Implementation of lunisolar algorithms & monthly grid generation
├── apps/               # Native applications (CLI and FTXUI-based TUI)
├── wasm/               # Emscripten bindings (binding.cpp) and Web frontend (web/index.html)
└── CMakeLists.txt      # CMake build configuration
```

### Build Instructions

#### 1. Native Build (Core Library, CLI & TUI)

**Prerequisites:**
* A C++17-compliant compiler (GCC / Clang)
* CMake >= 3.16
* **FTXUI** library (installed via your system package manager or CMake FetchContent)

**Release Build:**
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

**Debug Build (with debug symbols for `gdb` / AddressSanitizer):**
```bash
cmake -S . -B build-dbg -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG="-g -O0"
cmake --build build-dbg -j
```

**Run the TUI App:**
```bash
./build/apps/lunar-tui
```

#### 2. WebAssembly Build (Web App)

**Prerequisites:**
* [Emscripten SDK (`emsdk`)](https://emscripten.org/docs/getting_started/downloads.html) activated in your shell (`emcmake`, `em++`).

```bash
emcmake cmake -S wasm -B build-wasm -DCMAKE_BUILD_TYPE=Release
cmake --build build-wasm -j
```

Once built, the output directory will contain `lunar_app.js`, `lunar_app.wasm`, and `index.html`. Serve the directory with a local HTTP server:
```bash
python3 -m http.server 8080 -d build-wasm
```

Open `http://localhost:8080` in your browser.

### Keyboard & Mouse Controls (`lunar-tui`)

| Key / Action | Description |
| :--- | :--- |
| `←` `↓` `↑` `→` or `h` `j` `k` `l` | Move to previous/next day or previous/next week |
| `PageUp` / `[` | Go to previous month |
| `PageDown` / `]` | Go to next month |
| `g` | Open the Go-To-Date dialog (`YYYY-MM-DD`) |
| `t` | Jump back to today |
| `Left Click` | Select a date cell directly on the calendar grid |
| `q` or `Esc` | Close dialog / Quit application |

### Roadmap

* Display traditional Vietnamese holidays, festivals, and observances across both TUI and Web views.
* Add Sexagenary Cycle (Can Chi) details for day/month/year, auspicious hours (Giờ Hoàng Đạo), and the 24 Solar Terms to the detail pane.
* Add an interactive toggle to switch the first day of the week (Monday vs. Sunday) directly in the TUI and Web interfaces.
