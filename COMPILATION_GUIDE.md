# 🔨 Compilation Guide - Task Master

Complete guide to compile and run Task Master on any platform.

---

## 📋 Table of Contents
1. [Windows](#windows)
2. [macOS](#macos)
3. [Linux](#linux)
4. [Online Compilers](#online-compilers)
5. [IDE Setup](#ide-setup)
6. [Troubleshooting](#troubleshooting)

---

## Windows

### Method 1: MinGW (Recommended)

#### Install MinGW
1. Download: https://sourceforge.net/projects/mingw-w64/files/
2. Install to `C:\MinGW`
3. Add to PATH:
   - Right-click "This PC" → Properties
   - Advanced System Settings → Environment Variables
   - Edit "Path" → Add `C:\MinGW\bin`
4. Verify: Open CMD and type `g++ --version`

#### Compile and Run
```cmd
# Navigate to project folder
cd C:\path\to\task-master

# Compile
g++ TaskMaster.cpp -o TaskMaster.exe

# Run
TaskMaster.exe
```

### Method 2: Visual Studio

#### Install Visual Studio
1. Download: https://visualstudio.microsoft.com/downloads/
2. Install "Desktop development with C++"
3. Open "Developer Command Prompt for VS"

#### Compile and Run
```cmd
# Navigate to project folder
cd C:\path\to\task-master

# Compile
cl TaskMaster.cpp /EHsc /Fe:TaskMaster.exe

# Run
TaskMaster.exe
```

### Method 3: Cygwin

#### Install Cygwin
1. Download: https://www.cygwin.com/
2. During setup, select `gcc-g++` package
3. Open Cygwin Terminal

#### Compile and Run
```bash
cd /cygdrive/c/path/to/task-master
g++ TaskMaster.cpp -o TaskMaster
./TaskMaster
```

---

## macOS

### Install Xcode Command Line Tools

```bash
# Install
xcode-select --install

# Verify
g++ --version
```

### Compile and Run

```bash
# Navigate to project folder
cd ~/Documents/task-master

# Compile
g++ TaskMaster.cpp -o TaskMaster

# Make executable (if needed)
chmod +x TaskMaster

# Run
./TaskMaster
```

### Alternative: Use Clang

```bash
# Compile with Clang
clang++ TaskMaster.cpp -o TaskMaster -std=c++11

# Run
./TaskMaster
```

---

## Linux

### Ubuntu/Debian

#### Install GCC
```bash
sudo apt update
sudo apt install g++ build-essential
```

#### Compile and Run
```bash
# Navigate to project folder
cd ~/task-master

# Compile
g++ TaskMaster.cpp -o TaskMaster

# Run
./TaskMaster
```

### Fedora/RHEL/CentOS

#### Install GCC
```bash
sudo dnf install gcc-c++
# or
sudo yum install gcc-c++
```

#### Compile and Run
```bash
cd ~/task-master
g++ TaskMaster.cpp -o TaskMaster
./TaskMaster
```

### Arch Linux

#### Install GCC
```bash
sudo pacman -S gcc
```

#### Compile and Run
```bash
cd ~/task-master
g++ TaskMaster.cpp -o TaskMaster
./TaskMaster
```

---

## Online Compilers

No installation required! Use these online:

### 1. OnlineGDB
- URL: https://www.onlinegdb.com/online_c++_compiler
- Steps:
  1. Copy TaskMaster.cpp content
  2. Paste into editor
  3. Click "Run"

### 2. Repl.it
- URL: https://replit.com/languages/cpp
- Steps:
  1. Create new C++ repl
  2. Paste code
  3. Click "Run"

### 3. JDoodle
- URL: https://www.jdoodle.com/online-compiler-c++
- Simple interface for quick testing

### 4. Compiler Explorer
- URL: https://godbolt.org/
- Great for seeing compiled assembly

---

## IDE Setup

### Visual Studio Code

#### 1. Install Extensions
- C/C++ (Microsoft)
- Code Runner

#### 2. Configure
Create `.vscode/tasks.json`:
```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "build",
            "type": "shell",
            "command": "g++",
            "args": [
                "-g",
                "TaskMaster.cpp",
                "-o",
                "TaskMaster"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        }
    ]
}
```

#### 3. Build and Run
- Press `Ctrl+Shift+B` to build
- Press `F5` to run with debugger

### Code::Blocks

#### Setup
1. Download: http://www.codeblocks.org/downloads
2. Create new Console Application
3. Copy TaskMaster.cpp content

#### Compile and Run
- Press `F9` to build and run
- Or use Build menu → Build and Run

### CLion (JetBrains)

#### Setup
1. Download: https://www.jetbrains.com/clion/
2. Create new C++ project
3. Replace main.cpp with TaskMaster.cpp

#### Compile and Run
- Click green play button
- Or press `Shift+F10`

### Dev-C++

#### Setup
1. Download: https://sourceforge.net/projects/orwelldevcpp/
2. Create new Source File
3. Paste TaskMaster.cpp

#### Compile and Run
- Press `F11` to compile and run

---

## Advanced Compilation

### With Optimizations

```bash
# Level 2 optimization
g++ -O2 TaskMaster.cpp -o TaskMaster

# Level 3 optimization (maximum)
g++ -O3 TaskMaster.cpp -o TaskMaster
```

### With Debug Symbols

```bash
# Include debug information
g++ -g TaskMaster.cpp -o TaskMaster

# Use with GDB debugger
gdb ./TaskMaster
```

### With Warnings

```bash
# Enable all warnings
g++ -Wall -Wextra TaskMaster.cpp -o TaskMaster

# Treat warnings as errors
g++ -Wall -Werror TaskMaster.cpp -o TaskMaster
```

### Specify C++ Standard

```bash
# C++11
g++ -std=c++11 TaskMaster.cpp -o TaskMaster

# C++14
g++ -std=c++14 TaskMaster.cpp -o TaskMaster

# C++17
g++ -std=c++17 TaskMaster.cpp -o TaskMaster
```

### Static Linking (Windows)

```bash
# Create standalone executable
g++ TaskMaster.cpp -o TaskMaster.exe -static-libgcc -static-libstdc++
```

---

## Troubleshooting

### Error: "g++ is not recognized"

**Windows:**
```cmd
# Add to PATH manually
set PATH=%PATH%;C:\MinGW\bin

# Or use full path
C:\MinGW\bin\g++ TaskMaster.cpp -o TaskMaster.exe
```

**macOS/Linux:**
```bash
# Install GCC
# Ubuntu: sudo apt install g++
# macOS: xcode-select --install
```

### Error: "iostream: No such file"

**Solution:** Ensure you have C++ compiler, not just C compiler
```bash
# Install C++ compiler
sudo apt install g++  # Not just gcc
```

### Error: Undefined reference to `WinMain`

**Solution:** You're using wrong compiler settings
```bash
# Use console subsystem
g++ TaskMaster.cpp -o TaskMaster.exe -mconsole
```

### Error: Box characters not displaying

**Windows:**
- Use Windows Terminal instead of CMD
- Or use UTF-8 encoding: `chcp 65001`

**Linux/macOS:**
- Ensure terminal supports UTF-8
- Set locale: `export LANG=en_US.UTF-8`

### Error: Permission denied (Linux/macOS)

```bash
# Make executable
chmod +x TaskMaster

# Then run
./TaskMaster
```

### Warning: Implicit declaration

**Solution:** Add missing headers or use C++11+
```bash
g++ -std=c++11 TaskMaster.cpp -o TaskMaster
```

---

## Build Scripts

### Windows Batch File (compile.bat)

```batch
@echo off
echo Compiling Task Master...
g++ TaskMaster.cpp -o TaskMaster.exe -std=c++11
if %ERRORLEVEL% EQU 0 (
    echo Compilation successful!
    echo Running Task Master...
    TaskMaster.exe
) else (
    echo Compilation failed!
    pause
)
```

### Linux/macOS Shell Script (compile.sh)

```bash
#!/bin/bash
echo "Compiling Task Master..."
g++ TaskMaster.cpp -o TaskMaster -std=c++11

if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running Task Master..."
    ./TaskMaster
else
    echo "Compilation failed!"
    exit 1
fi
```

Make executable:
```bash
chmod +x compile.sh
./compile.sh
```

### Makefile

```makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = TaskMaster
SRC = TaskMaster.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
```

Usage:
```bash
make          # Compile
make run      # Compile and run
make clean    # Remove executable
```

---

## Performance Tips

### Compile with Optimizations
```bash
g++ -O3 -march=native TaskMaster.cpp -o TaskMaster
```

### Profile Your Code
```bash
# Compile with profiling
g++ -pg TaskMaster.cpp -o TaskMaster

# Run to generate profile data
./TaskMaster

# Analyze with gprof
gprof TaskMaster gmon.out > analysis.txt
```

### Check Binary Size
```bash
# Linux/macOS
ls -lh TaskMaster

# Windows
dir TaskMaster.exe
```

### Strip Debug Symbols (Reduce Size)
```bash
strip TaskMaster
```

---

## Cross-Compilation

### Windows to Linux
```bash
# Install mingw
sudo apt install mingw-w64

# Compile
x86_64-w64-mingw32-g++ TaskMaster.cpp -o TaskMaster.exe
```

---

## Quick Reference

| Platform | Compiler | Compile Command |
|----------|----------|-----------------|
| Windows (MinGW) | g++ | `g++ TaskMaster.cpp -o TaskMaster.exe` |
| Windows (MSVC) | cl | `cl TaskMaster.cpp /EHsc` |
| macOS | g++/clang++ | `g++ TaskMaster.cpp -o TaskMaster` |
| Linux | g++ | `g++ TaskMaster.cpp -o TaskMaster` |

---

**Need more help?** Email: avijaiswal346@gmail.com

**Happy Coding! 🚀**