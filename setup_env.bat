@echo off
setlocal

echo ==================================================
echo SecureVault++ Environment Check & Setup Assistant
echo ==================================================
echo.

:: 1. Check for CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] CMake is NOT found in PATH.
    echo Please install CMake from https://cmake.org/download/
    goto :Fail
) else (
    echo [OK] CMake found.
)

:: 2. Check for VCPKG
where vcpkg >nul 2>nul
if %errorlevel% neq 0 (
    if exist "C:\vcpkg\vcpkg.exe" (
        echo [OK] VCPKG found at C:\vcpkg
        set "VCPKG_PATH=C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    ) else (
        echo [WARNING] VCPKG not found in PATH or standard location.
        echo Assuming you might use a different package manager or need to install it.
        echo If you have vcpkg installed elsewhere, you will need to specify the toolchain file manually.
        echo.
        echo To install FLTK via vcpkg (Recommended):
        echo   1. git clone https://github.com/microsoft/vcpkg
        echo   2. .\vcpkg\bootstrap-vcpkg.bat
        echo   3. .\vcpkg\vcpkg install fltk
        echo.
    )
) else (
    echo [OK] VCPKG found in PATH.
    set "VCPKG_PATH=[AUTO_DETECTED_BUT_NEED_ROOT_PATH]"
)

:: 3. Create Build Dir
if not exist build (
    mkdir build
    echo [INFO] Created 'build' directory.
)

echo.
echo ==================================================
echo Ready to Build?
echo ==================================================
echo.
echo Option 1: Build with VCPKG (Recommend this if you followed instructions)
echo    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
echo    cmake --build build
echo.
echo Option 2: Build with MSYS2/MinGW (If you installed fltk via pacman)
echo    cmake -S . -B build -G "MinGW Makefiles"
echo    cmake --build build
echo.
echo Option 3: Just try generic configuration
echo    cmake -S . -B build
echo    cmake --build build
echo.

pause

:Fail
echo.
echo Please resolve dependencies and try again.
endlocal
