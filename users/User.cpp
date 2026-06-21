#include "User.h"

using namespace std;

User::User(const string& cnic) : cnic(cnic) {}

string User::getCNIC() const {
    return cnic;
}