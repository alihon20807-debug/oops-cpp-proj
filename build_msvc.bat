@echo off
setlocal

:: Path to vcvarsall.bat
set VCVARS="C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
if not exist %VCVARS% (
    echo Error: vcvarsall.bat not found at %VCVARS%
    exit /b 1
)

:: Initialize MSVC environment
call %VCVARS% x64

:: Path to CMake
set CMAKE="C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"

:: Create and enter build directory
if not exist build mkdir build
pushd build

:: Reconfigure
echo Reconfiguring with CMake...
%CMAKE% -G "NMake Makefiles" -DOpenCV_DIR="C:/Users/aliho/Documents/college/oops cpp proj/opencv/build/x64/vc16/lib" ..

if %ERRORLEVEL% NEQ 0 (
    echo CMake configuration failed.
    popd
    exit /b %ERRORLEVEL%
)

:: Copy OpenCV DLLs to build directory
echo Copying dependencies...
copy /Y "..\opencv\build\x64\vc16\bin\opencv_*.dll" . >nul
copy /Y "..\opencv\build\java\x64\opencv_java*.dll" . >nul

:: Build
echo Building with NMake...
nmake

if %ERRORLEVEL% NEQ 0 (
    echo Build failed.
    popd
    exit /b %ERRORLEVEL%
)

echo Build successful!
echo Running Detector...
Detector.exe ..\test.png

popd
