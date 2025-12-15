@echo off
setlocal

if exist build (
    rmdir /s /q build
)
mkdir build
cd build

cmake -G "MinGW Makefiles" ..
if %errorlevel% neq 0 (
    exit /b 1
)

cmake --build .
if %errorlevel% neq 0 (
    exit /b 1
)

start SecureVaultPP.exe

endlocal
