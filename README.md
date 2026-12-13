# Nanobot Desktop (Linux)

This project uses an icon inspired by the official [Nanobot](https://github.com/HKUDS/nanobot/) project. This is a personal project developed as a fan of the original Nanobot tool.

Thank you to the [Nanobot](https://github.com/HKUDS/nanobot/) developers for creating such an amazing tool. I recommend supporting the official project.

A native Linux desktop application developed in C++ and Qt 6, designed exclusively as a dedicated browser and background system tray controller for **Nanobot**.

It runs silently in the system tray, allowing you to open, hide, or reload the Nanobot web interface with a single click.

---

https://github.com/user-attachments/assets/6bee6b68-6a36-4d26-8a06-c97397c9a201

---

## Features

- 🚀 **Dedicated & Optimized Browser:** Automatically loads `http://127.0.0.1:8765/#/new` (configurable IP/port).
- ⚙️ **System Tray:** Continuous background execution without interrupting your workflow.
- 🔔 **Integrated Notifications:** Receives and displays web notifications as native Linux desktop notifications via `notify-send`.
- 🛠️ **Connection Manager:** Friendly interface to retry connection and configure server IP/hostname and port with validation.
- 🎨 **Minimalist Aesthetic:** No heavy navigation bars or redundant buttons; designed to blend seamlessly with XFCE, KDE Plasma, GNOME, and other desktop environments.
- 💾 **Persistent Settings:** Remembers window geometry (position, size, maximized state) and connection settings (IP/hostname/Port) across sessions.
- 🍪 **Persistent Cookies & Storage:** Uses a dedicated `QWebEngineProfile` to persist cookies, localStorage, and IndexedDB so web configurations are preserved.
- 🔒 **Single Instance Prevention:** Ensures only one instance of the application runs at a time. If a second instance is launched, it activates the existing window.
- 🌙 **Background Mode:** Start the application hidden in the system tray with `--background` flag (ideal for autostart).
- ℹ️ **About Dialog:** Information about the application and author accessible from the system tray menu.

---

## Demo

<video src="https://raw.githubusercontent.com/edualbercas/nanobot-desktop/main/demo.mp4" width="480" controls></video>

---

## Build Requirements & Dependencies

To build and package Nanobot Desktop, you need a C++17-compatible compiler, CMake, and **Qt 6 development libraries (Widgets and WebEngine)**.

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
   cd nanobot-desktop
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

This generates the standalone binary `nanobot-desktop`. You can test it immediately:
```bash
./nanobot-desktop
```

---

## Usage

Run the application with optional command-line arguments:

```bash
nanobot-desktop [options]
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
nanobot-desktop --background
# or
nanobot-desktop -b
```

The application will run in the background with the system tray icon available to open the window when needed.

---

## System Installation

To install the binary globally so it's available in your `PATH`:

```bash
sudo make install
```

By default, it installs to `/usr/local/bin/nanobot-desktop`.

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
- **No Bloat:** Completely free of heavy JS frameworks (Electron, Tauri) or intermediate software layers.
- **Native Integration:** Works on X11 and Wayland, integrates with any desktop environment.

## Recent Improvements

- **IP/Hostname validation** in connection settings (supports IPv4, IPv6, and RFC 1123 hostnames)
- **Window geometry persistence** on all hide/close actions (tray menu, tray icon click, window close)
- **Application identity** set via `QApplication::setOrganizationName/ApplicationName` for proper QSettings paths
- **Native notifications** via `notify-send` (GTK/DBus compatible, works on XFCE, KDE, GNOME, etc.)
- **Single instance prevention** using `QLocalServer` to ensure only one instance runs at a time.
- **Background mode** (`--background` / `-b`) to start hidden in system tray.
- **About dialog** with author info (Eduardo Castillo - hellocodelinux@gmail.com) accessible from system tray.
- **Default URL path** set to `/#/new` for Nanobot web interface.
