#include "storage/SecureStorage.hpp"
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <iostream>

namespace fs = std::filesystem;

bool SecureStorage::fileExists(const std::string& filepath) {
    return fs::exists(filepath);
}

std::vector<uint8_t> SecureStorage::readFile(const std::string& filepath) {
    std::ifstream file(filepath, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Failed to open file for reading: " + filepath);
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> buffer(size);
    if (file.read((char*)buffer.data(), size)) {
        return buffer;
    }
    throw std::runtime_error("Failed to read file content");
}

void SecureStorage::writeFile(const std::string& filepath, const std::vector<uint8_t>& data) {
    std::string tmpPath = filepath + ".tmp";
    
    {
        std::ofstream file(tmpPath, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Failed to open temp file for writing: " + tmpPath);
        }
        file.write((const char*)data.data(), data.size());
        if (!file) {
             throw std::runtime_error("Write failed to temp file");
        }
    }
    
    if (fs::exists(filepath)) {
        try {
            fs::rename(tmpPath, filepath);
        } catch (...) {
            fs::remove(filepath);
            fs::rename(tmpPath, filepath);
        }
    } else {
        fs::rename(tmpPath, filepath);
    }
}
