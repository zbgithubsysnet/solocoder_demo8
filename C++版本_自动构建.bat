@echo off
setlocal enabledelayedexpansion

echo ========================================
echo MedVision 3D - C++ Auto Build Script
echo ========================================
echo.

set VCPKG_ROOT=%USERPROFILE%\vcpkg
set BUILD_DIR=%~dp0build

:: [1/6] Check CMake
echo [1/6] Checking CMake...
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo CMake not found, installing via winget...
    winget install --id Kitware.CMake -e --accept-package-agreements --accept-source-agreements
    if %errorlevel% neq 0 (
        echo CMake installation failed, please install manually
        pause
        exit /b 1
    )
    echo Please re-run this script to refresh environment variables
    pause
    exit /b 0
)
cmake --version
echo.

:: [2/6] Check Visual Studio
echo [2/6] Checking Visual Studio...
where msbuild >nul 2>&1
if %errorlevel% neq 0 (
    echo Visual Studio not found, installing via winget...
    winget install --id Microsoft.VisualStudio.2022.Community -e --accept-package-agreements --accept-source-agreements
    if %errorlevel% neq 0 (
        echo Visual Studio installation failed, please install manually
        pause
        exit /b 1
    )
    echo Please re-run this script to refresh environment variables
    pause
    exit /b 0
)
echo Visual Studio found
echo.

:: [3/6] Check vcpkg
echo [3/6] Checking vcpkg...
if not exist "%VCPKG_ROOT%\vcpkg.exe" (
    echo vcpkg not found, installing...
    cd %USERPROFILE%
    if not exist vcpkg (
        git clone https://github.com/microsoft/vcpkg.git
        if %errorlevel% neq 0 (
            echo git clone failed, please check if git is installed
            pause
            exit /b 1
        )
    )
    cd vcpkg
    call bootstrap-vcpkg.bat
    echo vcpkg installation completed
) else (
    echo vcpkg found: %VCPKG_ROOT%
)
echo.

:: [4/6] Install vcpkg packages
echo [4/6] Installing vcpkg packages...
cd %VCPKG_ROOT%
call vcpkg install glfw3 glad imgui stb glm nlohmann-json --triplet x64-windows
echo.

:: [5/6] CMake Configure
echo [5/6] Configuring CMake...
cd /d "%~dp0"
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"
cmake .. -DCMAKE_TOOLCHAIN_FILE="%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" -A x64
if %errorlevel% neq 0 (
    echo CMake configuration failed
    pause
    exit /b 1
)
echo.

:: [6/6] Build Project
echo [6/6] Building project...
cmake --build . --config Debug
if %errorlevel% neq 0 (
    echo Build failed
    pause
    exit /b 1
)
echo.

echo ========================================
echo Build Completed!
echo ========================================
echo Executable: %BUILD_DIR%\Debug\MedVision3D.exe
echo.
echo Run program now? (Y/N)
set /p RUN=
if /i "%RUN%"=="Y" (
    "%BUILD_DIR%\Debug\MedVision3D.exe"
)
pause
