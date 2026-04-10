@echo off
setlocal

echo ========================================
echo   WSL Build System for Shape Detector
echo ========================================
echo.

:: Check if WSL is available
wsl --status >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo [!] Error: WSL is not available on this system.
    pause
    exit /b 1
)

:: Clean build directory to avoid CMake conflicts between Windows and Linux
echo [1/3] Preparing build environment...
if exist build (
    echo     - Removing existing build artifacts...
    rd /s /q build
)
mkdir build

:: Run build in WSL
echo [2/3] Compiling project in WSL (Ubuntu)...
wsl bash -c "cd build && cmake .. && make"

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [!] Build failed in WSL. Check if libopencv-dev is installed.
    echo     Run 'sudo apt update && sudo apt install -y libopencv-dev g++ cmake' in WSL.
    pause
    exit /b %ERRORLEVEL%
)

echo.
echo [+] Build successful!
echo.

:: Run the detector
echo [3/3] Running Detector in WSL...
wsl bash -c "cd build && ./Detector ../test.png"

echo.
echo ========================================
echo   Process Complete
echo ========================================
pause
