#include "core/CredentialManager.hpp"
#include "crypto/EncryptionEngine.hpp"
#include "storage/SecureStorage.hpp"
#include <random>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cstring>

static void appendInt(std::vector<uint8_t>& buf, uint32_t val) {
    buf.push_back((val >> 24) & 0xFF);
    buf.push_back((val >> 16) & 0xFF);
    buf.push_back((val >> 8) & 0xFF);
    buf.push_back(val & 0xFF);
}

static uint32_t readInt(const std::vector<uint8_t>& buf, size_t& offset) {
    if (offset + 4 > buf.size()) throw std::runtime_error("Buffer underflow");
    uint32_t val = (buf[offset] << 24) | (buf[offset+1] << 16) | (buf[offset+2] << 8) | buf[offset+3];
    offset += 4;
    return val;
}

static void appendString(std::vector<uint8_t>& buf, const std::string& str) {
    appendInt(buf, (uint32_t)str.size());
    buf.insert(buf.end(), str.begin(), str.end());
}

static std::string readString(const std::vector<uint8_t>& buf, size_t& offset) {
    uint32_t len = readInt(buf, offset);
    if (offset + len > buf.size()) throw std::runtime_error("Buffer underflow");
    std::string s(buf.begin() + offset, buf.begin() + offset + len);
    offset += len;
    return s;
}

CredentialManager::CredentialManager(const std::string& storagePath) : dbPath(storagePath) {}

bool CredentialManager::hasExistingDatabase() const {
    return SecureStorage::fileExists(dbPath);
}

void CredentialManager::createDatabase(const std::string& masterPassword) {
    currentMasterPassword = masterPassword;
    credentials.clear();
    isAuthenticated = true;
    save();
}

bool CredentialManager::login(const std::string& masterPassword) {
    try {
        std::vector<uint8_t> fileContent = SecureStorage::readFile(dbPath);
        if (fileContent.size() < 16) return false; 
        
        std::string salt(fileContent.begin(), fileContent.begin() + 16);
        std::vector<uint8_t> encryptedData(fileContent.begin() + 16, fileContent.end());
        
        std::vector<uint8_t> key = EncryptionEngine::deriveKey(masterPassword, salt);
        
        std::string plaintext = EncryptionEngine::decrypt(encryptedData, key);
        
        deserialize(plaintext);
        
        currentMasterPassword = masterPassword;
        isAuthenticated = true;
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

void CredentialManager::addCredential(const Credential& cred) {
    if (!isAuthenticated) throw std::logic_error("Not authenticated");
    credentials.push_back(cred);
    save();
}

void CredentialManager::updateCredential(const Credential& cred) {
    if (!isAuthenticated) throw std::logic_error("Not authenticated");
    for (auto& c : credentials) {
        if (c.id == cred.id) {
            c = cred;
            break;
        }
    }
    save();
}

void CredentialManager::deleteCredential(const std::string& id) {
    if (!isAuthenticated) throw std::logic_error("Not authenticated");
    credentials.erase(std::remove_if(credentials.begin(), credentials.end(),
        [&id](const Credential& c) { return c.id == id; }), credentials.end());
    save();
}

std::vector<Credential> CredentialManager::getCredentials() const {
    if (!isAuthenticated) return {};
    return credentials;
}

std::string CredentialManager::serialize() const {
    std::vector<uint8_t> buffer;
    appendInt(buffer, (uint32_t)credentials.size());
    for (const auto& c : credentials) {
        appendString(buffer, c.id);
        appendString(buffer, c.site);
        appendString(buffer, c.username);
        appendString(buffer, c.password);
        appendString(buffer, c.description);
    }
    return std::string(buffer.begin(), buffer.end());
}

void CredentialManager::deserialize(const std::string& data) {
    std::vector<uint8_t> buffer(data.begin(), data.end());
    size_t offset = 0;
    
    if (buffer.size() < 4) {
        if (buffer.empty()) { credentials.clear(); return; }
        throw std::runtime_error("Corrupted Data");
    }
    
    uint32_t count = readInt(buffer, offset);
    credentials.clear();
    
    for (uint32_t i = 0; i < count; ++i) {
        Credential c;
        c.id = readString(buffer, offset);
        c.site = readString(buffer, offset);
        c.username = readString(buffer, offset);
        c.password = readString(buffer, offset);
        c.description = readString(buffer, offset);
        credentials.push_back(c);
    }
}

void CredentialManager::save() {
    if (!isAuthenticated) throw std::logic_error("Cannot save without password");
    
    std::string salt(16, '\0');
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    for(int i=0; i<16; ++i) salt[i] = (char)dis(gen);
    
    std::vector<uint8_t> key = EncryptionEngine::deriveKey(currentMasterPassword, salt);
    
    std::string plain = serialize();
    
    std::vector<uint8_t> cipher = EncryptionEngine::encrypt(plain, key);
    
    std::vector<uint8_t> finalFile;
    finalFile.insert(finalFile.end(), salt.begin(), salt.end());
    finalFile.insert(finalFile.end(), cipher.begin(), cipher.end());
    
    SecureStorage::writeFile(dbPath, finalFile);
}
