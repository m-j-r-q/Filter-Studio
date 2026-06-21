#ifndef CUSTOMERUSER_H
#define CUSTOMERUSER_H

#include "User.h"
#include "../managers/CatalogManager.h"
#include "../managers/SessionManager.h"
#include "../session/FilterSession.h"
#include "../managers/ImageManager.h"

class CustomerUser : public User {
private:
    std::string fullName;
    CatalogManager& cat;
    SessionManager& sm;

public:
    CustomerUser(const std::string& cnic, const std::string& fullName, CatalogManager& cat, SessionManager& sm);

    void menu() override;

private:
    void runFilterSession();
};


#endif