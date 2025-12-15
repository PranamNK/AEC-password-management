# SecureVault++ (SV++)

**A Production-Quality, Offline-First Secure Password Manager**

## Overview
SecureVault++ is a C++ desktop application designed to securely manage user credentials. Built with a focus on security, transparency, and modularity, it employs a custom academic implementation of a Feistel Network-based encryption engine to ensure data privacy. The application operates entirely offline, storing data in a local encrypted text file.

## Features
- **Strong Encryption**: Custom academic implementation of a Feistel Cipher (AES-like structure) with CBC mode.
- **Secure Key Derivation**: PBKDF2-simulated iterative hashing to derive keys from the master password and random salt.
- **Offline Storage**: No cloud dependency; all data is stored locally in `securevault.dat`.
- **Modern UI**: Clean, dark-themed interface built with FLTK.
- **Memory Safety**: Passwords are masked in UI and decrypted only in ephemeral memory buffers.

## System Architecture
The system follows a strict layered architecture:

1.  **UI Layer (FLTK)**: `LoginWindow`, `DashboardWindow`. Handles user interaction.
2.  **AppController**: Bridges UI and Business Logic.
3.  **CredentialManager**: Manages the lifecycle of credential objects and handles serialization/deserialization.
4.  **EncryptionEngine**: Core cryptographic module (Feistel Cipher + Key Schedule).
5.  **SecureStorage**: Low-level file I/O operations.

## Encryption Logic (Academic Documentation)
The project implements a custom symmetric block cipher for educational purposes:
- **Cipher Structure**: Balanced Feistel Network (16 Rounds).
- **Block Size**: 128-bit.
- **Key Size**: 256-bit (Derived).
- **Round Function**: Linear feedback shift (Rotate) `XOR` Non-linear S-Box substitution.
- **Mode of Operation**: Cipher Block Chaining (CBC) with random IV.
- **Padding**: PKCS#7.

**Storage Format (`securevault.dat`)**:
```
[SALT (16 Bytes)] [IV (16 Bytes)] [Encrypted Block 1] [Encrypted Block 2] ... [Encrypted Block N]
```
The file begins with a 16-byte random salt used for key derivation, followed by the IV and the ciphertext.

## Build Instructions

### Prerequisites
- C++17 Compiler (GCC, Clang, MSVC)
- CMake 3.10+
- FLTK Library 1.3 or 1.4

### Linux (Ubuntu/Debian)
1. Install dependencies:
   ```bash
   sudo apt-get install build-essential cmake libfltk1.3-dev
   ```
2. Build:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ./SecureVaultPP
   ```

### Windows (Simplest Method with MSYS2)
1. **Install MSYS2**: Download from [msys2.org](https://www.msys2.org/).
2. **Open MSYS2 UCRT64 Terminal**.
3. **Install Dependencies**:
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-fltk
   ```
4. **Build & Run**:
   ```bash
   # Navigate to your project folder
   cd "c:/ACADAMIC PROJECTS/sem-3/password manager"
   ./build_and_run.bat
   ```

## Usage
1. **First Run**: Enter a strong Master Password to initialize the vault.
2. **Dashboard**: Add, View (Show), Edit, or Delete credentials.
3. **Safety**: When you close the app, memory is freed, and no plaintext remains.

## Code Structure
- `src/ui`: Window classes and widgets.
- `src/core`: Business logic (Controller, Manager).
- `src/crypto`: Encryption engine.
- `src/storage`: File I/O.
- `src/model`: Data structures.
