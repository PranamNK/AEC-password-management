---
description: Build and Run SecureVault++
---

# Build Workflow

This workflow compiles the SecureVault++ application. 
**Prerequisites**: Ensure `cmake` and a C++ compiler are installed. You must also have the **FLTK** library installed and visible to CMake.

1. Create and enter the build directory:
```bash
mkdir build
cd build
```

2. Configure the project (CMake):
```bash
cmake ..
```
*If this step fails, ensure FLTK is installed. On Windows with vcpkg: `cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake`*

3. Compile the executable:
```bash
cmake --build .
```

4. Run the Application (Windows):
```bash
.\src\Debug\SecureVaultPP.exe
# OR
.\src\SecureVaultPP.exe
```
