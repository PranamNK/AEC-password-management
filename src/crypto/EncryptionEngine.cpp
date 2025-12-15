#include "crypto/EncryptionEngine.hpp"
#include <vector>
#include <string>
#include <cstring>
#include <stdexcept>
#include <random>
#include <algorithm>
#include <iostream>

using namespace std;

static const uint8_t SBOX[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

static uint32_t rol(uint32_t value, int bits) {
    return (value << bits) | (value >> (32 - bits));
}

static uint32_t mix32(uint32_t h) {
    h ^= h >> 16;
    h *= 0x85ebca6b;
    h ^= h >> 13;
    h *= 0xc2b2ae35;
    h ^= h >> 16;
    return h;
}

std::vector<uint8_t> EncryptionEngine::deriveKey(const std::string& password, const std::string& salt) {
    std::vector<uint8_t> key(32);
    uint32_t params[8] = {0}; 
    
    for(size_t i=0; i<password.size(); ++i) params[i % 8] ^= (unsigned char)password[i];
    for(size_t i=0; i<salt.size(); ++i) params[(i + password.size()) % 8] ^= (unsigned char)salt[i];
    
    for (int i = 0; i < 10000; ++i) {
        for (int j = 0; j < 8; ++j) {
            params[j] += i;
            params[j] = mix32(params[j]);
            params[j] ^= params[(j+1)%8];
        }
    }
    
    for(int i=0; i<32; ++i) {
        key[i] = (params[i/4] >> ((i%4)*8)) & 0xFF;
    }
    
    return key;
}

uint32_t EncryptionEngine::feistelF(uint32_t R, uint32_t K) {
    uint32_t t = R ^ K;
    uint8_t b0 = SBOX[(t >> 0) & 0xFF];
    uint8_t b1 = SBOX[(t >> 8) & 0xFF];
    uint8_t b2 = SBOX[(t >> 16) & 0xFF];
    uint8_t b3 = SBOX[(t >> 24) & 0xFF];
    
    uint32_t sub = (b3 << 24) | (b2 << 16) | (b1 << 8) | b0;
    return rol(sub, 5); 
}

void EncryptionEngine::encryptBlock(uint8_t* block, const std::vector<uint8_t>& key) {
    uint32_t L0, L1, R0, R1;
    std::memcpy(&L0, block, 4);
    std::memcpy(&L1, block + 4, 4);
    std::memcpy(&R0, block + 8, 4);
    std::memcpy(&R1, block + 12, 4);
    
    for (int i = 0; i < NUM_ROUNDS; ++i) {
         uint32_t K0 = 0, K1 = 0;
         std::memcpy(&K0, &key[(i*4) % 16], 4); 
         std::memcpy(&K1, &key[16 + (i*4) % 16], 4); 
         
         uint32_t tempL0 = L0;
         uint32_t tempL1 = L1;
         
         L0 = R0;
         L1 = R1;
         
         R0 = tempL0 ^ feistelF(R0, K0);
         R1 = tempL1 ^ feistelF(R1, K1 ^ i); 
    }
    
    uint32_t temp;
    temp = L0; L0 = R0; R0 = temp;
    temp = L1; L1 = R1; R1 = temp;

    std::memcpy(block, &L0, 4);
    std::memcpy(block + 4, &L1, 4);
    std::memcpy(block + 8, &R0, 4);
    std::memcpy(block + 12, &R1, 4);
}

void EncryptionEngine::decryptBlock(uint8_t* block, const std::vector<uint8_t>& key) {
    uint32_t L0, L1, R0, R1;
    std::memcpy(&L0, block, 4);
    std::memcpy(&L1, block + 4, 4);
    std::memcpy(&R0, block + 8, 4);
    std::memcpy(&R1, block + 12, 4);

    uint32_t temp;
    temp = L0; L0 = R0; R0 = temp;
    temp = L1; L1 = R1; R1 = temp;

    for (int i = NUM_ROUNDS - 1; i >= 0; --i) {
         uint32_t K0 = 0, K1 = 0;
         std::memcpy(&K0, &key[(i*4) % 16], 4);
         std::memcpy(&K1, &key[16 + (i*4) % 16], 4);

         uint32_t prevR0 = L0;
         uint32_t prevR1 = L1;
         
         uint32_t prevL0 = R0 ^ feistelF(L0, K0);
         uint32_t prevL1 = R1 ^ feistelF(L1, K1 ^ i);
         
         L0 = prevL0;
         L1 = prevL1;
         R0 = prevR0;
         R1 = prevR1;
    }
    
    std::memcpy(block, &L0, 4);
    std::memcpy(block + 4, &L1, 4);
    std::memcpy(block + 8, &R0, 4);
    std::memcpy(block + 12, &R1, 4);
}

std::vector<uint8_t> EncryptionEngine::generateRandomIV() {
    std::vector<uint8_t> iv(BLOCK_SIZE);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    for (int i = 0; i < BLOCK_SIZE; ++i) iv[i] = dis(gen);
    return iv;
}

std::vector<uint8_t> EncryptionEngine::addPadding(const std::string& input) {
    std::vector<uint8_t> data(input.begin(), input.end());
    size_t padLen = BLOCK_SIZE - (data.size() % BLOCK_SIZE);
    for (size_t i = 0; i < padLen; ++i) {
        data.push_back((uint8_t)padLen);
    }
    return data;
}

std::string EncryptionEngine::removePadding(const std::vector<uint8_t>& paddedInput) {
    if (paddedInput.empty()) return "";
    uint8_t padLen = paddedInput.back();
    if (padLen == 0 || padLen > BLOCK_SIZE || padLen > paddedInput.size()) {
        throw std::runtime_error("Decryption Error: Invalid Padding");
    }
    for (size_t i = 0; i < padLen; ++i) {
         if (paddedInput[paddedInput.size() - 1 - i] != padLen) {
             throw std::runtime_error("Decryption Error: Invalid Padding Bytes");
         }
    }
    return std::string(paddedInput.begin(), paddedInput.end() - padLen);
}

std::vector<uint8_t> EncryptionEngine::encrypt(const std::string& plaintext, const std::vector<uint8_t>& key) {
    if (key.size() != 32) throw std::invalid_argument("Key must be 32 bytes");
    
    std::vector<uint8_t> padded = addPadding(plaintext);
    std::vector<uint8_t> iv = generateRandomIV();
    
    std::vector<uint8_t> result = iv; 
    
    std::vector<uint8_t> previousBlock = iv;
    
    for (size_t i = 0; i < padded.size(); i += BLOCK_SIZE) {
        uint8_t block[BLOCK_SIZE];
        std::memcpy(block, &padded[i], BLOCK_SIZE);
        
        for (int j = 0; j < BLOCK_SIZE; ++j) {
            block[j] ^= previousBlock[j];
        }
        
        encryptBlock(block, key);
        
        std::vector<uint8_t> encryptedBlock(block, block + BLOCK_SIZE);
        result.insert(result.end(), encryptedBlock.begin(), encryptedBlock.end());
        
        previousBlock = encryptedBlock;
    }
    
    return result;
}

std::string EncryptionEngine::decrypt(const std::vector<uint8_t>& ciphertext, const std::vector<uint8_t>& key) {
    if (key.size() != 32) throw std::invalid_argument("Key must be 32 bytes");
    if (ciphertext.size() < BLOCK_SIZE) throw std::runtime_error("Ciphertext too short");
    if ((ciphertext.size() - BLOCK_SIZE) % BLOCK_SIZE != 0) throw std::runtime_error("Ciphertext length invalid");
    
    std::vector<uint8_t> iv(ciphertext.begin(), ciphertext.begin() + BLOCK_SIZE);
    std::vector<uint8_t> previousBlock = iv;
    std::vector<uint8_t> decryptedData;
    
    for (size_t i = BLOCK_SIZE; i < ciphertext.size(); i += BLOCK_SIZE) {
        uint8_t block[BLOCK_SIZE];
        std::memcpy(block, &ciphertext[i], BLOCK_SIZE);
        
        std::vector<uint8_t> currentCipherBlock(block, block + BLOCK_SIZE);
        
        decryptBlock(block, key);
        
        for (int j = 0; j < BLOCK_SIZE; ++j) {
            block[j] ^= previousBlock[j];
        }
        
        decryptedData.insert(decryptedData.end(), block, block + BLOCK_SIZE);
        
        previousBlock = currentCipherBlock;
    }
    
    return removePadding(decryptedData);
}
