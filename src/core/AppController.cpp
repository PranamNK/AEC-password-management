#include "core/AppController.hpp"
#include <random>
#include <iomanip>
#include <sstream>

static std::string generateUUID() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << dis(gen);
    }
    return ss.str();
}

AppController::AppController(const std::string& dbPath) {
    credManager = std::make_unique<CredentialManager>(dbPath);
}

bool AppController::isSetupRequired() const {
    return !credManager->hasExistingDatabase();
}

bool AppController::login(const std::string& password) {
    if (credManager->login(password)) {
        loggedIn = true;
        return true;
    }
    return false;
}

void AppController::setupMasterPassword(const std::string& password) {
    credManager->createDatabase(password);
    loggedIn = true;
}

void AppController::logout() {
    loggedIn = false; 
}

bool AppController::isLoggedIn() const {
    return loggedIn;
}

void AppController::addCredential(const std::string& site, const std::string& user, const std::string& pass, const std::string& desc) {
    Credential c;
    c.id = generateUUID();
    c.site = site;
    c.username = user;
    c.password = pass;
    c.description = desc;
    credManager->addCredential(c);
}

void AppController::updateCredential(const Credential& cred) {
    credManager->updateCredential(cred);
}

void AppController::deleteCredential(const std::string& id) {
    credManager->deleteCredential(id);
}

std::vector<Credential> AppController::getAllCredentials() const {
    return credManager->getCredentials();
}
