#ifndef SECURE_STORAGE_HPP
#define SECURE_STORAGE_HPP

#include <vector>
#include <string>
#include <cstdint>

class SecureStorage {
public:
    static bool fileExists(const std::string& filepath);
    static std::vector<uint8_t> readFile(const std::string& filepath);
    static void writeFile(const std::string& filepath, const std::vector<uint8_t>& data);
};

#endif
