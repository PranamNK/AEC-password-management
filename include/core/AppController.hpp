#ifndef APP_CONTROLLER_HPP
#define APP_CONTROLLER_HPP

#include "CredentialManager.hpp"
#include "model/Credential.hpp"
#include <string>
#include <vector>
#include <memory>

class AppController {
public:
    AppController(const std::string& dbPath);
    
    bool isSetupRequired() const;
    bool login(const std::string& password);
    void setupMasterPassword(const std::string& password);
    void logout();
    bool isLoggedIn() const;
    
    void addCredential(const std::string& site, const std::string& user, const std::string& pass, const std::string& desc);
    void updateCredential(const Credential& cred);
    void deleteCredential(const std::string& id);
    std::vector<Credential> getAllCredentials() const;
    
private:
    std::unique_ptr<CredentialManager> credManager;
    bool loggedIn = false;
};

#endif
