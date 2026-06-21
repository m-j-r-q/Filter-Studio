#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    std::string cnic;

public:
    User(const std::string& cnic);
    virtual void menu() = 0;

    std::string getCNIC() const;
    virtual ~User() {}
};

#endif