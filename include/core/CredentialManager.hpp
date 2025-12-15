#ifndef CREDENTIAL_MANAGER_HPP
#define CREDENTIAL_MANAGER_HPP

#include <vector>
#include <string>
#include <optional>
#include "model/Credential.hpp"

class CredentialManager {
public:
    CredentialManager(const std::string& storagePath);
    
    bool hasExistingDatabase() const;
    
    bool login(const std::string& masterPassword);
    
    void createDatabase(const std::string& masterPassword);
    
    void addCredential(const Credential& cred);
    void updateCredential(const Credential& cred);
    void deleteCredential(const std::string& id);
    
    std::vector<Credential> getCredentials() const;
    
    void save();
    
private:
    std::string dbPath;
    std::string currentMasterPassword;
    std::vector<Credential> credentials;
    bool isAuthenticated = false;
    
    std::string serialize() const;
    void deserialize(const std::string& data);
};

#endif
