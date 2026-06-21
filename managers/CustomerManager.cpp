#include "CustomerManager.h"
#include <fstream>
#include <iostream>
#include <functional>
#include <cctype>
using namespace std;


bool CustomerManager::isValidCNIC(const string& cnic) {
    if (cnic.size() != 13) return false;
    for (char c : cnic)
        if (!isdigit(c)) return false;
    return true;
}

bool CustomerManager::isValidPassword(const string& pwd) {
    if (pwd.size() != 9) return false;
    bool hasUpper = false, hasDigit = false;
    for (char c : pwd) {
        if (isupper(c)) hasUpper = true;
        if (isdigit(c)) hasDigit = true;
    }
    return hasUpper && hasDigit;
}

string hash_password(const string& str) {
    const int p = 31;
    const int m = 1e9 + 9;
    unsigned long long hash_value = 0;
    unsigned long long p_pow = 1;
    
    for (char c : str) {
        hash_value = (hash_value + (c - 'a' + 1) * p_pow) % m;
        p_pow = (p_pow * p) % m;
    }

    string hash = to_string(hash_value);

    return hash;
}

void CustomerManager::load() {
    customers.clear();
    blockedCnics.clear();

    try {
        ifstream cf(customersFile);
        if (!cf.is_open()) {
            cout << "[CustomerManager] customers.txt not found, starting fresh.\n";
        } else {
            string line;
            while (getline(cf, line)) {
                if (!line.empty())
                    customers.push_back(Customer::fromFileString(line));
            }
        }

        ifstream bf(blockedFile);
        if (bf.is_open()) {
            string line;
            while (getline(bf, line))
                if (!line.empty()) blockedCnics.push_back(line);
        }
    } catch (const exception& e) {
        cerr << "[CustomerManager] Load error: " << e.what() << "\n";
    }
}

void CustomerManager::save() const {
    try {
        ofstream cf(customersFile);
        for (const auto& c : customers)
            cf << c.toFileString() << "\n";

        ofstream bf(blockedFile);
        for (const auto& b : blockedCnics)
            bf << b << "\n";
    } catch (const exception& e) {
        cerr << "[CustomerManager] Save error: " << e.what() << "\n";
    }
}

string CustomerManager::registerCustomer(
    const string& cnic,   const string& password,
    const string& confirm, const string& fullName,
    const string& gender,  const string& phone,
    const string& city)
{
    if (!isValidCNIC(cnic))
        return "CNIC must be exactly 13 digits.";

    if (isBlocked(cnic))
        return "This CNIC is banned and cannot register.";

    if (findByCNIC(cnic) != nullptr)
        return "A customer with this CNIC already exists.";

    if (!isValidPassword(password))
        return "Password must be exactly 9 characters with at least 1 uppercase letter and 1 digit.";

    if (password != confirm)
        return "Passwords do not match.";

    if (gender != "M" && gender != "F" && gender != "Other")
        return "Gender must be M, F, or Other.";

    string hash = hash_password(password);

    customers.emplace_back(cnic, hash, fullName, gender, phone, city, false);
    save();
    return "";
}

bool CustomerManager::login(const string& cnic, const string& password) const {
    if (isBlocked(cnic)) return false;
    for (const auto& c : customers) {
        if (c.getCNIC() == cnic && c.getPassword() == hash_password(password))
            return true;
    }
    return false;
}

void CustomerManager::blockCustomer(const string& cnic) {
    for (auto& c : customers) {
        if (c.getCNIC() == cnic) {
            c.setIsBlocked(true);
            break;
        }
    }
    if (!isBlocked(cnic))
        blockedCnics.push_back(cnic);
    save();
    cout << "Customer " << cnic << " has been blocked.\n";
}

bool CustomerManager::isBlocked(const string& cnic) const {
    for (const auto& b : blockedCnics)
        if (b == cnic) return true;
    return false;
}

void CustomerManager::deleteCustomer(const string& cnic) {
    for (size_t i = 0; i < customers.size(); i++) {
        if (customers[i].getCNIC() == cnic) {
            customers.erase(customers.begin() + i);
            save();
            cout << "Customer " << cnic << " deleted.\n";
            return;
        }
    }
    cout << "Customer not found.\n";
}

void CustomerManager::displayAll() const {
    if (customers.empty()) {
        cout << "No customers registered.\n";
        return;
    }
    cout << "\n"
         << "+------+---------------+----------------------+--------+--------------+--------------+----------+\n"
         << "|  #   | CNIC          | Full Name            | Gender | Phone        | City         | Blocked  |\n"
         << "+------+---------------+----------------------+--------+--------------+--------------+----------+\n";
    int n = 1;
    for (const auto& c : customers) {
        printf("| %-4d | %-13s | %-20s | %-6s | %-12s | %-12s | %-8s |\n",
               n++,
               c.getCNIC().c_str(),
               c.getFullName().c_str(),
               c.getGender().c_str(),
               c.getPhone().c_str(),
               c.getCity().c_str(),
               c.getIsBlocked() ? "YES" : "no");
    }
    cout << "+------+---------------+----------------------+--------+--------------+--------------+----------+\n";
}

Customer* CustomerManager::findByCNIC(const string& cnic) {
    for (auto& c : customers)
        if (c.getCNIC() == cnic) return &c;
    return nullptr;
}

Customer* CustomerManager::findByName(const string& name) {
    for (auto& c : customers)
        if (c.getFullName().find(name) != string::npos) return &c;
    return nullptr;
}

