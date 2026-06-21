#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <string>

class Customer {
private:
    std::string cnic;
    std::string password;
    std::string fullName;
    std::string gender;
    std::string phone;
    std::string city;
    bool isBlocked;

public:
    Customer();
    Customer(const std::string& cnic, const std::string& password, const std::string& fullName, const std::string& gender, const std::string& phone,   const std::string& city, bool isBlocked = false);

    std::string getCNIC() const;
    std::string getPassword()const;
    std::string getName() const;
    std::string getFullName()const;
    std::string getGender() const;
    std::string getPhone() const;
    std::string getCity() const;
    bool getIsBlocked()const;

    void setName(const std::string& n);
    void setPassword(const std::string& p);
    void setIsBlocked(bool b);

    std::string toFileString() const;
    static Customer fromFileString(const std::string& line);
};

#endif