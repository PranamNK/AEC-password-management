cmake_minimum_required(VERSION 3.15)
project(SecureVaultPP)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- FLTK Vendoring Options ---
# Prevent FLTK from building tests, demos, and gl to save time and dependencies
set(FLTK_BUILD_TEST OFF CACHE BOOL " " FORCE)
set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL " " FORCE)
set(FLTK_BUILD_GL OFF CACHE BOOL " " FORCE)
set(FLTK_BUILD_FORMS OFF CACHE BOOL " " FORCE)
set(FLTK_USE_SYSTEM_LIBPNG OFF CACHE BOOL " " FORCE)
set(FLTK_USE_SYSTEM_LIBJPEG OFF CACHE BOOL " " FORCE)
set(FLTK_USE_SYSTEM_ZLIB OFF CACHE BOOL " " FORCE)
set(OPTION_USE_GL OFF CACHE BOOL " " FORCE)

# Check if FLTK is cloned
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/fltk/CMakeLists.txt")
    message(STATUS "Integrating FLTK from external/fltk...")
    add_subdirectory(external/fltk)
else()
    message(FATAL_ERROR "FLTK not found in 'external/fltk'. Please run: git clone https://github.com/fltk/fltk.git external/fltk")
endif()

# Include Directories
include_directories(include)
# Also include FLTK headers (the target should handle this, but explicit include helps if they use internal headers)
include_directories(external/fltk)
include_directories(${CMAKE_CURRENT_BINARY_DIR}/external/fltk) 

# Source Files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Executable
if(WIN32)
    # On Windows, suppress console if release, or keep it for debug
    add_executable(SecureVaultPP WIN32 ${SOURCES})
else()
    add_executable(SecureVaultPP ${SOURCES})
endif()

# Link Libraries
# Use the 'fltk' target defined by the subdirectory
target_link_libraries(SecureVaultPP fltk)

# On Windows, we might need extra libs if not handled by FLTK target
if(WIN32)
    target_link_libraries(SecureVaultPP wsock32 comctl32)
endif()
