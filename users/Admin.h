#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include "../managers/CustomerManager.h"
#include "../managers/CatalogManager.h"
#include "../managers/SessionManager.h"

class Admin : public User {
private:
    CustomerManager& cm;
    CatalogManager& cat;
    SessionManager& sm;

public:
    Admin(const std::string& cnic, CustomerManager& cm, CatalogManager&  cat, SessionManager&  sm);

    void menu() override;

private:
    void manageCustomers();
    void manageCatalog();

};

#endif