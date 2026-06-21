#include "Customer.h"
#include <sstream>
using namespace std;


Customer::Customer() : cnic(""), password(""), fullName(""), gender(""), phone(""), city(""), isBlocked(false) {}

Customer::Customer(const string& cnic, const string& password, const string& fullName, const string& gender, const string& phone, const string& city, bool isBlocked) : cnic(cnic), password(password), fullName(fullName), gender(gender), phone(phone), city(city), isBlocked(isBlocked) {}

string Customer::getCNIC()const { return cnic; }
string Customer::getPassword() const { return password; }
string Customer::getName() const { return fullName; }
string Customer::getFullName() const { return fullName; }
string Customer::getGender() const { return gender; }
string Customer::getPhone() const { return phone; }
string Customer::getCity() const { return city; }
bool Customer::getIsBlocked() const { return isBlocked; }

void Customer::setName(const string& n) { fullName  = n; }
void Customer::setPassword(const string& p) { password  = p; }
void Customer::setIsBlocked(bool b) { isBlocked = b; }


string Customer::toFileString() const {
    return cnic + "|" + password + "|" + fullName + "|" + gender + "|" + phone + "|" + city + "|" + (isBlocked ? "1" : "0");
}

Customer Customer::fromFileString(const string& line) { 
    stringstream ss(line);
    string cnic, pwd, name, gender, phone, city, blocked;
    getline(ss, cnic,'|');
    getline(ss, pwd,'|');
    getline(ss, name,'|');
    getline(ss, gender,'|');
    getline(ss, phone,'|');
    getline(ss, city,'|');
    getline(ss, blocked,'|');
    return Customer(cnic, pwd, name, gender, phone, city, blocked == "1");
}