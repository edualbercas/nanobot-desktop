# Agent Desktop (Linux)

A native Linux desktop application developed in C++ and Qt 6, designed as a generic dedicated browser and background system tray controller for **AI Agents** (web-based interfaces like Nanobot, Open WebUI, LibreChat, etc.).

It runs silently in the system tray, allowing you to open, hide, or reload the agent web interface with a single click.

---

## Features

- 🚀 **Dedicated & Optimized Browser:** Automatically loads a full URL (configurable, default: `http://127.0.0.1:8765/#/new`).
- ⚡ **GPU Hardware Acceleration:** OpenGL/Vulkan support via Qt WebEngine (Chromium) for smooth rendering, WebGL, accelerated 2D canvas, and video decode.
- ⚙️ **System Tray:** Continuous background execution without interrupting your workflow.
- 🔔 **Integrated Notifications:** Receives and displays web notifications as native Linux desktop notifications via `notify-send`.
- 🛠️ **Connection Manager:** Friendly interface to retry connection and configure the full server URL (including path and query parameters, e.g., `http://127.0.0.1:18789/new?agent=main`) with validation.
- 🎨 **Minimalist Aesthetic:** No heavy navigation bars or redundant buttons; designed to blend seamlessly with XFCE, KDE Plasma, GNOME, and other desktop environments.
- 💾 **Persistent Settings:** Remembers window geometry (position, size, maximized state) and connection URL across sessions.
- 🍪 **Persistent Cookies & Storage:** Uses a dedicated `QWebEngineProfile` to persist cookies, localStorage, and IndexedDB so web configurations are preserved.
- 🔒 **Single Instance Prevention:** Ensures only one instance of the application runs at a time. If a second instance is launched, it activates the existing window.
- 🌙 **Background Mode:** Start the application hidden in the system tray with `--background` flag (ideal for autostart).
- ℹ️ **About Dialog:** Information about the application and author accessible from the system tray menu.

---

## Demo


https://github.com/user-attachments/assets/625c001a-bac8-484d-96ef-3757be2078e6



---

## GPU Hardware Acceleration

The application includes optimized GPU acceleration support for Linux desktops (X11/Wayland) with NVIDIA, AMD, and Intel GPUs.

### Enabled Features
- **GPU Rasterization** - Offloads drawing operations to GPU
- **Zero-Copy Buffers** - Reduces CPU-GPU memory copies
- **Accelerated 2D Canvas** - Hardware-accelerated HTML5 canvas
- **Accelerated Video Decode** - Hardware video decoding (VA-API/VDPAU/NVDEC)
- **WebGL / WebGL2** - Full 3D graphics support in web content
- **Canvas Out-of-Process Rasterization** - Improved stability and performance

### Configuration
The app automatically configures optimal Chromium flags for your GPU:
- **NVIDIA (proprietary drivers)**: Uses native OpenGL/Vulkan via GBM
- **AMD/Intel (Mesa)**: Uses Vulkan or OpenGL via Mesa
- **X11 (XFCE, KDE, etc.)**: Forces XCB platform for best compatibility

### Verify GPU Acceleration
1. Open the application
2. Right-click → **Inspect** (opens DevTools)
3. Navigate to `chrome://gpu`
4. Check **Graphics Feature Status** - all items should show "Hardware accelerated"

### Troubleshooting
If you experience issues on older GPUs (e.g., NVIDIA Kepler/GT 700 series):
```bash
# Force software rendering (disables GPU acceleration)
export QTWEBENGINE_CHROMIUM_FLAGS="--disable-gpu --disable-gpu-compositing"
agent-desktop
```

---

## Build Requirements & Dependencies

To build and package Agent Desktop, you need a C++17-compatible compiler, CMake, and **Qt 6 development libraries (Widgets and WebEngine)**.

### Install dependencies by distribution:

#### On Void Linux:
```bash
sudo xbps-install -S cmake gcc qt6-base-devel qt6-webengine-devel
```

#### On Ubuntu / Debian:
```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev qt6-webengine-dev
```

#### On Fedora:
```bash
sudo dnf install gcc-c++ cmake qt6-qtbase-devel qt6-qtwebengine-devel
```

#### On Arch Linux:
```bash
sudo pacman -S clang cmake qt6-base qt6-webengine
```

---

## Build Instructions

Follow these steps to compile the application:

1. **Enter the project directory:**
   ```bash
   cd agent-desktop
   ```

2. **Create and configure the build directory:**
   ```bash
   mkdir -p build
   cd build
   cmake ..
   ```

3. **Compile the project:**
   ```bash
   make -j$(nproc)
   ```

This generates the standalone binary `agent-desktop`. You can test it immediately:
```bash
./agent-desktop
```

---

## Usage

Run the application with optional command-line arguments:

```bash
agent-desktop [options]
```

### Options

| Option | Description |
|--------|-------------|
| `-h, --help` | Display help message |
| `-v, --version` | Display version information |
| `-b, --background` | Start application in background (don't show main window on startup) |

### Background Mode

Start the application hidden in the system tray (ideal for autostart entries):

```bash
agent-desktop --background
# or
agent-desktop -b
```

The application will run in the background with the system tray icon available to open the window when needed.

---

## System Installation

To install the binary globally so it's available in your `PATH`:

```bash
sudo make install
```

By default, it installs to `/usr/local/bin/agent-desktop`.

---

## Project Structure

The source code is structured cleanly and optimally:

```text
.
├── CMakeLists.txt         # CMake project configuration
├── README.md              # Documentation & instructions
└── src
    ├── main.cpp           # Application entry point (sets org/app name for QSettings)
    ├── mainwindow.cpp     # Main window, system tray & notification handling
    └── mainwindow.h       # MainWindow class header
```

---

## Quality & Performance

- **Smart Memory Usage:** CPU and GPU usage drops significantly when the window is minimized or sent to the background via the system tray.
- **GPU Accelerated Rendering:** Hardware-accelerated WebGL, Canvas 2D, and video decode via Chromium GPU process.
- **No Bloat:** Completely free of heavy JS frameworks (Electron, Tauri) or intermediate software layers.
- **Native Integration:** Works on X11 and Wayland, integrates with any desktop environment.

## Recent Improvements

- **GPU Hardware Acceleration (OpenGL/Vulkan)** via Qt WebEngine - optimized Chromium flags for NVIDIA, AMD, Intel GPUs on X11/Wayland
- **Full URL configuration** in connection settings (supports path and query parameters, e.g., `http://127.0.0.1:18789/new?agent=main`)
- **Window geometry persistence** on all hide/close actions (tray menu, tray icon click, window close)
- **Application identity** set via `QApplication::setOrganizationName/ApplicationName` for proper QSettings paths
- **Native notifications** via `notify-send` (GTK/DBus compatible, works on XFCE, KDE, GNOME, etc.)
- **Single instance prevention** using `QLocalServer` to ensure only one instance runs at a time.
- **Background mode** (`--background` / `-b`) to start hidden in system tray.
- **About dialog** with author info (Eduardo Castillo - hellocodelinux@gmail.com) accessible from system tray.
- **Generic agent support** - works with any web-based AI agent interface (Nanobot, Open WebUI, LibreChat, etc.)
- **Robot emoji icon** (🤖) for generic agent representation