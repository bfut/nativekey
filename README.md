# nativekey
A small cross-platform GUI tool that reads keyboard/controller input and forwards it over UDP to a receiver.
Built with Dear ImGui + GLFW + OpenGL, it compiles natively on Linux and cross-compiles from WSL2/Ubuntu to a self-contained Windows executable via MinGW-w64.

## Compilation
```
nativekey/
├── LICENSE
├── README.md
├── CMakeLists.txt
├── mingw-toolchain.cmake
├── src/
│   ├── main.cpp
│   ├── input_sender.hpp
│   └── input_sender.cpp
├── include/
│   ├── imgui/                  # git clone
│   │   ├── imgui.h
│   │   ├── imgui.cpp
│   │   ├── imgui_draw.cpp
│   │   ├── imgui_widgets.cpp
│   │   ├── imgui_tables.cpp
│   │   ├── LICENSE.txt
│   │   └── backends/
│   │       ├── imgui_impl_glfw.cpp
│   │       ├── imgui_impl_glfw.h
│   │       ├── imgui_impl_opengl3.cpp
│   │       └── imgui_impl_opengl3.h
│   └── glfw/                   # download glfw-3.4.bin.WIN64.zip from the GLFW GitHub releases
│       ├── include/
│       │   └── GLFW/
│       │       └── glfw3.h
│       └── lib-mingw-w64/
│           └── libglfw3.a
└── scripts/
    └── check-dlls.sh           # validates the Windows exe depends only on system DLLs
```

### Prerequisites
```sh
sudo apt install cmake
mkdir include
cd include
git clone https://github.com/ocornut/imgui

sudo apt install mingw-w64  # if compiling for Windows
sudo apt install libglfw3-dev  # if compiling for Linux
```
* Get GLFW: download glfw-3.4.bin.WIN64.zip from the GLFW GitHub releases
* GLFW 3.4 header/lib compatibility: the headers in ``include/glfw/include`` must match the version of libglfw3.a

### Windows
Cross-compiled from Ubuntu 26.04 LTS.
```sh
cmake -S . -B build-win -DCMAKE_TOOLCHAIN_FILE=mingw-toolchain.cmake
cmake --build build-win
# build-win/nativekey.exe
```
- Reset with ``rm -rf build-win``
- Verify we only depend on Windows system DLLs with ``./scripts/check-dlls.sh``

### Linux
Ubuntu 26.04 LTS
```sh
cmake -S . -B build-linux
cmake --build build-linux
# ./build-linux/nativekey
```
- Reset with ``rm -rf build-linux``

## Usage
| # | Scenario | Sender | Receiver | Networking Mode Required | Key Prerequisites | Notes |
|---|---|---|---|---|---|---|
| 1 | **nativekey.exe → WSL2** | Windows exe (`127.0.0.1:9999`) | Python listener on WSL2 (`0.0.0.0:9999`) | **`networkingMode=mirrored`** in `.wslconfig` | `.wslconfig` has `[wsl2] networkingMode=mirrored`; WSL restarted (`wsl --shutdown`); Python listener running in WSL2; destination `127.0.0.1:9999` | Default NAT mode does **not** forward UDP via `wslrelay`; mirrored mode shares the network stack and makes localhost bidirectional |
| 2 | **nativekey.exe → remote server (SSH)** | Windows exe (`<server-ip>:9999` or `127.0.0.1:9999` via tunnel) | Python listener on server (`0.0.0.0:9999`) | N/A (direct UDP over LAN/WAN) | UDP inbound allowed on server firewall; listener bound to `0.0.0.0:9999`; if UDP blocked, use `ssh -L 9999:127.0.0.1:9999 user@server` and send to `127.0.0.1:9999` | No WSL involved; works from any Windows machine with network reachability |
| 3 | **nativekey (Linux) inside WSL2 → WSL2** | Linux binary in WSL2 (`127.0.0.1:9999`) | Python listener in WSL2 (`0.0.0.0:9999`) | **Not required** (same network namespace) | Both sender and listener running in the same WSL2 distro; listener on `0.0.0.0:9999` | Sender and receiver share the WSL2 network stack; localhost works out of the box |
| 4 | **nativekey (Linux) native → native** | Linux binary on host (`127.0.0.1:9999`) | Python listener on host (`0.0.0.0:9999`) | N/A | Listener running on same host; no firewall blocking localhost UDP | Simplest case; no WSL, no Docker networking concerns |
| 5 | **nativekey (Linux) WSL or native → remote server (SSH)** | Linux binary (`<server-ip>:9999` or `127.0.0.1:9999` via tunnel) | Python listener on server (`0.0.0.0:9999`) | N/A | UDP inbound allowed on server; or `ssh -L 9999:127.0.0.1:9999 user@server` and send to `127.0.0.1:9999` | Identical to scenario 2 from the sender's perspective; only the binary differs |

To enable mirrored mode, add to `C:\Users\<you>\.wslconfig` and restart WSL via `wsl --shutdown`.
```ini
[wsl2]
networkingMode=mirrored
```

## Testing
```sh
python ./testing/receiver.py
```

## Protocol
Fixed-length binary frame, little-endian:

    uint32 seq
    uint32 buttons    # bit0=W bit1=A bit2=S bit3=D bit4=dot bit5=dash
    uint8  auth[16]   # reserved, zero-filled

The sender targets `127.0.0.1:9999` by default.
A minimal Python listener for testing is included.

## License
CC0 1.0 Universal - https://creativecommons.org/publicdomain/zero/1.0
