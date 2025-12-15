#ifndef ENCRYPTION_ENGINE_HPP
#define ENCRYPTION_ENGINE_HPP

#include <string>
#include <vector>
#include <cstdint>

class EncryptionEngine {
public:
    static std::vector<uint8_t> deriveKey(const std::string& password, const std::string& salt);
    static std::vector<uint8_t> encrypt(const std::string& plaintext, const std::vector<uint8_t>& key);
    static std::string decrypt(const std::vector<uint8_t>& ciphertext, const std::vector<uint8_t>& key);

private:
    static const int BLOCK_SIZE = 16;
    static const int NUM_ROUNDS = 16;

    static void encryptBlock(uint8_t* block, const std::vector<uint8_t>& key);
    static void decryptBlock(uint8_t* block, const std::vector<uint8_t>& key);
    
    static uint32_t feistelF(uint32_t R, uint32_t K);

    static std::vector<uint8_t> addPadding(const std::string& input);
    static std::string removePadding(const std::vector<uint8_t>& paddedInput);
    
    static std::vector<uint8_t> generateRandomIV();
};

#endif
