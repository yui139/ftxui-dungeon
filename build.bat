@echo off
chcp 65001 >nul
set PATH=F:\qkzwz\mingw64\bin;D:\C++homework\.tools\cmake-3.31.6-windows-x86_64\bin;%PATH%
cd /d "D:\C++homework\ftxui-dungeon"
if not exist build mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
if %errorlevel% neq 0 (
    echo CMake failed, error: %errorlevel%
    pause
    exit /b %errorlevel%
)
mingw32-make
if %errorlevel% neq 0 (
    echo Build failed, error: %errorlevel%
    pause
    exit /b %errorlevel%
)
echo Build success!
.\dungeon.exe
