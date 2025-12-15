#ifndef CREDENTIAL_HPP
#define CREDENTIAL_HPP

#include <string>

struct Credential {
    std::string id;
    std::string site;
    std::string username;
    std::string password;
    std::string description;
};

#endif
