# SDL2 Project Template

A simple SDL2 project template with vcpkg dependency management, demonstrating graphics rendering with SDL2_gfx and SDL2_ttf.

## Table of Contents

- [Prerequisites](#prerequisites)
- [Getting Started](#getting-started)
- [Building the Project](#building-the-project)
- [Running the Application](#running-the-application)
- [Project Structure](#project-structure)
- [Adding New Files](#adding-new-files)
- [Adding New Libraries](#adding-new-libraries)
- [Troubleshooting](#troubleshooting)

---

## Prerequisites

### All

Install [VSCode](https://code.visualstudio.com/download) and the **C/C++ extenstion** and the **CMake Tools extension**.

### Windows

## 1. Install Chocolatey
Run PowerShell **as Administrator**, then paste this command and press **Enter**:

```powershell
Set-ExecutionPolicy Bypass -Scope Process -Force; [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072; iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))
```

## 2. Install All Tools
After Chocolatey is installed, run this in the same PowerShell window:

```powershell
choco install -y cmake ninja git mingw
```

This installs:
- **CMake** (build system)  
- **Ninja** (fast build tool)  
- **Git** (version control)  
- **MinGW-w64** (gcc/g++ compiler)

## 3. Verify Installation
Run the following commands to confirm everything works:

```bash
cmake --version
ninja --version
git --version
g++ --version
```

### macOS

1. **Xcode Command Line Tools**
   ```bash
   xcode-select --install
   ```

2. **CMake** (3.19+ recommended; 3.21+ enables automatic DLL copying on Windows)
   ```bash
   brew install cmake
   ```

3. **Ninja Build System**
   ```bash
   brew install ninja
   ```

### Linux (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build git pkg-config
```

### Linux (Fedora/RHEL)

```bash
sudo dnf install gcc gcc-c++ cmake ninja-build git pkgconfig
```

---

## Getting Started

### 1. Clone the Repository

```bash
git clone --recurse-submodules <your-repo-url>
cd <your-project-folder>
```

> **Note:** The `--recurse-submodules` flag is important to initialize the vcpkg submodule.

If you forgot to use `--recurse-submodules`, run:

```bash
git submodule update --init --recursive
```

### 2. Bootstrap vcpkg

vcpkg is included as a submodule and manages all SDL2 dependencies.

#### Windows (PowerShell)

```powershell
.\vcpkg\bootstrap-vcpkg.bat
```

#### macOS/Linux

```bash
./vcpkg/bootstrap-vcpkg.sh
```

---

## Building the Project

### Windows

```powershell
# Configure the project
cmake --preset debug-windows

# Build
cmake --build .\build\debug
```

The executable will be at: `build\debug\<executable-name>.exe`

### macOS/Linux

```bash
# Configure the project
cmake --preset debug-macos
#OR
cmake --preset debug-linux

# Build
cmake --build ./build/debug
```

The executable will be at: `build/debug/<executable-name>`

---

## Running the Application

### Windows

```powershell
.\build\debug\<executable-name>.exe
```

### macOS/Linux

```bash
./build/debug/<executable-name>
```

> **Note:** Replace `<executable-name>` with your actual executable name (e.g., `hello_world`).

### Controls

- **Mouse Move**: Blue rectangle follows your cursor
- **Click Circle**: Changes circle from red to green while pressed
- **ESC**: Exit the application
- **Close Window (X)**: Exit the application

---

## Project Structure

```
your-project-folder/
├── main.cpp              # Main application entry point
├── Connect4.h            # Connect4 game class header
├── Connect4.cpp          # Connect4 game implementation
├── CMakeLists.txt        # CMake build configuration
├── CMakePresets.json     # CMake preset configurations
├── vcpkg.json            # vcpkg dependency manifest
├── vcpkg/                # vcpkg package manager (submodule)
├── .vscode/              # VS Code/Cursor configuration
│   ├── launch.json       # Debug/run configurations
│   ├── tasks.json        # Build tasks
│   └── settings.json     # Editor settings
└── build/                # Build output directory (generated)
```

---

## Adding New Files

### Adding Source Files

1. **Create your new `.cpp` and `.h` files** in the project root

2. **Edit `CMakeLists.txt`** to include your new source file:

```cmake
add_executable(
    <your-executable-name>
    main.cpp
    Connect4.cpp
    YourNewFile.cpp    # <-- Add your file here
)
```

3. **Rebuild the project:**

```bash
cmake --build build
```

> **Note:** You only need to add `.cpp` files to CMakeLists.txt. Header files (`.h`) are automatically discovered through `#include` directives.

### Example: Adding a New Game Class

1. Create `Chess.h` and `Chess.cpp`
2. Update `CMakeLists.txt`:

```cmake
add_executable(
    <your-executable-name>
    main.cpp
    Connect4.cpp
    Chess.cpp          # New file added
)
```

3. Rebuild: `cmake --build build`

---

## Adding New Libraries

This project uses **vcpkg** for dependency management. All libraries are configured for the `x64-mingw-dynamic` triplet on Windows, which is compatible with MinGW-w64.

### Step 1: Add Library to vcpkg.json

Edit `vcpkg.json` and add your library to the `dependencies` array:

```json
{
  "name": "your-project-name",
  "version-string": "0.1.0",
  "builtin-baseline": "...",
  "dependencies": [
    "sdl2",
    "sdl2-gfx",
    "sdl2-ttf",
    "your-new-library"    // <-- Add here
  ]
}
```

### Step 2: Install the Library

#### Windows (PowerShell)

```powershell
.\vcpkg\vcpkg.exe install --triplet x64-mingw-dynamic
```

#### macOS (use `x64-osx` or `arm64-osx`)

```bash
./vcpkg/vcpkg install --triplet x64-osx
```

#### Linux (use `x64-linux`)

```bash
./vcpkg/vcpkg install --triplet x64-linux
```

### Step 3: Update CMakeLists.txt

Add the `find_package` and link commands:

```cmake
# Find packages
find_package(SDL2 CONFIG REQUIRED)
find_package(sdl2-gfx CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)
find_package(YourLibrary CONFIG REQUIRED)  # <-- Add this

# Link libraries
target_link_libraries(<your-executable-name> PRIVATE
    SDL2::SDL2
    SDL2::SDL2_gfx
    SDL2_ttf::SDL2_ttf
    YourLibrary::YourLibrary              # <-- Add this
)
```

### Step 4: Reconfigure and Build

```bash
# Clean and reconfigure
rm -rf build  # or Remove-Item -Recurse -Force build on Windows
cmake --preset default

# Build
cmake --build build
```

### Example: Adding SDL2_image

1. Edit `vcpkg.json`:
```json
"dependencies": [
  "sdl2",
  "sdl2-gfx",
  "sdl2-ttf",
  "sdl2-image"
]
```

2. Install:
```bash
./vcpkg/vcpkg install --triplet x64-mingw-dynamic  # Windows
```

3. Update `CMakeLists.txt`:
```cmake
find_package(SDL2_image CONFIG REQUIRED)
target_link_libraries(<your-executable-name> PRIVATE
    SDL2::SDL2
    SDL2::SDL2_gfx
    SDL2_ttf::SDL2_ttf
    SDL2_image::SDL2_image
)
```

4. Rebuild:
```bash
cmake --build build
```

### Finding Available Libraries

Search the vcpkg repository:

```bash
# Search for packages
./vcpkg/vcpkg search sdl

# Get package info
./vcpkg/vcpkg search sdl2-mixer --x-full-desc
```

Or browse online: [vcpkg.io/packages](https://vcpkg.io/en/packages.html)

---

## Troubleshooting

### "vcpkg submodule not found"

```bash
git submodule update --init --recursive
./vcpkg/bootstrap-vcpkg.sh  # or .bat on Windows
```

### "Compiler not found" or "gcc/g++ not in PATH"

**Windows:**
- Ensure MinGW-w64's `bin` directory is in your PATH
- Restart your terminal after installation
- Verify: `gcc --version` and `g++ --version`

**macOS:**
- Install Xcode Command Line Tools: `xcode-select --install`

**Linux:**
- Install build essentials: `sudo apt install build-essential`

### "CMake version too old"

Download the latest CMake from [cmake.org](https://cmake.org/download/) or use your package manager:

```bash
# macOS
brew upgrade cmake

# Ubuntu/Debian (may need to add Kitware APT repository)
sudo apt install cmake
```

### "DLLs not found" when running (Windows)

The project automatically copies DLLs to the build directory. If you still get errors:

1. Check that DLLs are in `build/win-mingw-debug/`
2. Rebuild: `cmake --build build --clean-first`
3. Ensure you're running from the correct directory

### Build fails with "undefined reference to SDL_main"

This means SDL2main isn't properly linked. Verify in `CMakeLists.txt`:

```cmake
target_compile_definitions(<your-executable-name> PRIVATE SDL_MAIN_HANDLED)
```

And ensure you're using `SDL_main` instead of `main`:

```cpp
int SDL_main(int argc, char* argv[])  // Correct
// NOT: int main()
```

### vcpkg installs wrong triplet (MSVC instead of MinGW)

Make sure `CMakePresets.json` specifies the correct triplet:

```json
{
  "cacheVariables": {
    "VCPKG_TARGET_TRIPLET": "x64-mingw-dynamic"
  }
}
```

Clean and reconfigure:

```bash
rm -rf build
cmake --preset default
```

### Play button in VS Code/Cursor not working

1. Ensure `.vscode/launch.json` and `.vscode/tasks.json` exist
2. Install the "CMake Tools" extension
3. Press `Ctrl+Shift+P` → "CMake: Select a Kit" → Choose GCC
4. Use F5 or the play button in the status bar

---

## Additional Resources

- [SDL2 Documentation](https://wiki.libsdl.org/)
- [SDL2_gfx Documentation](http://www.ferzkopp.net/wordpress/2016/01/02/sdl_gfx-sdl2_gfx/)
- [SDL2_ttf Documentation](https://www.libsdl.org/projects/SDL_ttf/)
- [vcpkg Documentation](https://vcpkg.io/)
- [CMake Documentation](https://cmake.org/documentation/)
