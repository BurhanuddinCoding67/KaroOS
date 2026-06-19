@echo off
REM Karo OS Build Script for Windows
REM This script automates building Karo OS ISO from Windows using WSL

setlocal enabledelayedexpansion

set PROJECT_NAME=Karo OS
set PROJECT_PATH=%~dp0
cd /d "%PROJECT_PATH%"

echo.
echo ================================================
echo %PROJECT_NAME% Build System (Windows)
echo ================================================
echo.

REM Check if WSL is installed
where wsl >nul 2>nul
if errorlevel 1 (
    color 0C
    echo [ERROR] WSL is not installed or not in PATH
    echo.
    echo To use this script, you need WSL 2 installed:
    echo   wsl --install
    echo.
    echo After installing WSL, you can use this script to build
    echo.
    color 07
    pause
    exit /b 1
)

REM Parse command line arguments
if "%1"=="" (
    set BUILD_TARGET=iso
) else (
    set BUILD_TARGET=%1
)

if "%BUILD_TARGET%"=="help" (
    echo Available targets:
    echo   build [target]      - Build target (default: iso)
    echo   iso                 - Build complete ISO
    echo   kernel              - Build kernel only
    echo   clean               - Clean build artifacts
    echo   distclean           - Remove all build output
    echo   rebuild             - Clean build everything
    echo   setup               - Setup build environment (first time)
    echo   shell               - Open WSL shell
    echo   help                - Show this help
    echo.
    echo Examples:
    echo   build.bat           - Builds ISO (default^)
    echo   build.bat kernel    - Builds kernel only
    echo   build.bat setup     - Setup environment
    echo.
    exit /b 0
)

if "%BUILD_TARGET%"=="setup" (
    echo [*] Setting up build environment...
    echo [*] This will install required tools and may ask for password
    echo.
    call wsl bash build/scripts/setup.sh
    echo.
    echo [+] Setup complete! You can now use:
    echo    build.bat iso
    echo.
    pause
    exit /b 0
)

if "%BUILD_TARGET%"=="shell" (
    echo [*] Opening WSL terminal...
    call wsl
    exit /b 0
)

REM Verify build tools
echo [*] Checking build tools...
call wsl which make >nul 2>&1
if errorlevel 1 (
    color 0C
    echo [ERROR] Build tools not installed
    echo.
    echo Please run setup first:
    echo   build.bat setup
    echo.
    color 07
    pause
    exit /b 1
)

REM Run the build
echo [*] Building %PROJECT_NAME% %BUILD_TARGET%...
echo.

call wsl make -C %PROJECT_PATH% %BUILD_TARGET%

if errorlevel 1 (
    color 0C
    echo.
    echo [ERROR] Build failed!
    echo.
    color 07
    pause
    exit /b 1
)

color 0A
echo.
echo ================================================
echo [+] Build complete!
echo ================================================
echo.

REM Check if ISO was created
if exist "build\output\KaroOS.iso" (
    for /f %%A in ('dir /b "build\output\KaroOS.iso"') do (
        echo ISO file: %%A
    )
    echo Location: %PROJECT_PATH%build\output\KaroOS.iso
    echo.
    echo To boot in VirtualBox:
    echo   1. Create new VM
    echo   2. Settings -^> Storage -^> Add ISO
    echo   3. Select KaroOS.iso
    echo   4. Boot VM
) else (
    if "%BUILD_TARGET%"=="iso" (
        color 0C
        echo [WARNING] ISO file not found after build!
        color 07
    )
)

echo.
color 07
pause
exit /b 0
