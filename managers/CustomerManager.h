#ifndef CUSTOMERMANAGER_H
#define CUSTOMERMANAGER_H

#include <vector>
#include <string>
#include "../users/Customer.h"

class CustomerManager {
private:
    std::vector<Customer> customers;
    std::vector<std::string> blockedCnics;

    const std::string customersFile = "data/customers.txt";
    const std::string blockedFile   = "data/blocked.txt";

    static bool isValidCNIC(const std::string& cnic);
    static bool isValidPassword(const std::string& pwd);

public:
    void load();
    void save() const;

    std::string registerCustomer(const std::string& cnic,   const std::string& password, const std::string& confirm, const std::string& fullName, const std::string& gender,  const std::string& phone, const std::string& city);
    
    bool login(const std::string& cnic, const std::string& password) const;

    void blockCustomer(const std::string& cnic);
    bool isBlocked(const std::string& cnic) const;
    void deleteCustomer(const std::string& cnic);

    void displayAll() const;
    Customer* findByCNIC(const std::string& cnic);
    Customer* findByName(const std::string& name);
};

#endif