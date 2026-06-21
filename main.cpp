#include <iostream>
#include <string>
#include <limits>

#include "managers/CustomerManager.h"
#include "managers/CatalogManager.h"
#include "managers/SessionManager.h"
#include "users/Admin.h"
#include "users/CustomerUser.h"

using namespace std;

const string ADMIN_CNIC     = "0000000000000";
const string ADMIN_PASSWORD = "Admin1234";

static void printBanner() {
    cout << "\n+------------------------------------------+\n";
    cout <<   "|          IMAGE FILTER STUDIO             |\n";
    cout <<   "+------------------------------------------+\n";
    cout <<   "|  1. Admin Login                          |\n";
    cout <<   "|  2. Customer Login                       |\n";
    cout <<   "|  3. New Customer? Register here          |\n";
    cout <<   "|  4. Exit                                 |\n";
    cout <<   "+------------------------------------------+\n";
    cout << "Your choice: ";
}

static void doAdminLogin(CustomerManager& cm,
                         CatalogManager&  cat,
                         SessionManager&  sm) {
    string cnic, pwd;
    cout << "Admin CNIC: ";     cin >> cnic;
    cout << "Admin Password: "; cin >> pwd;

    if (cnic == ADMIN_CNIC && pwd == ADMIN_PASSWORD) {
        cout << "Admin login successful.\n";
        Admin admin(cnic, cm, cat, sm);
        admin.menu();
    } else {
        cout << "Invalid admin credentials.\n";
    }
}

static void doCustomerLogin(CustomerManager& cm, CatalogManager&  cat, SessionManager&  sm) {
    cm.load();
    string cnic, pwd;
    int attempts = 0;

    while (attempts < 3) {
        cout << "CNIC: ";     cin >> cnic;
        cout << "Password: "; cin >> pwd;

        if (cm.isBlocked(cnic)) {
            cout << "This account is blocked. Contact admin.\n";
            return;
        }

        if (cm.login(cnic, pwd)) {
            Customer* c = cm.findByCNIC(cnic);
            string name = c ? c->getFullName() : cnic;
            cout << "Login successful. Welcome, " << name << "!\n";
            CustomerUser cu(cnic, name, cat, sm);
            cu.menu();
            return;
        }

        attempts++;
        int remaining = 3 - attempts;
        if (remaining > 0)
            cout << "Wrong CNIC or password. " << remaining << " attempt(s) left.\n";
    }

    cout << "Too many failed attempts. Returning to main menu.\n";
}


static void doRegistration(CustomerManager& cm) {
    cm.load();

    string cnic, pwd, confirm, name, gender, phone, city;

    cout << "\n=== Customer Registration ===\n";
    cout << "Full Name: ";       cin.ignore(); getline(cin, name);
    cout << "CNIC (13 digits): "; cin >> cnic;
    cout << "Password (9 chars, 1 uppercase, 1 digit): "; cin >> pwd;
    cout << "Confirm Password: "; cin >> confirm;
    cout << "Gender (M/F/Other): "; cin >> gender;
    cout << "Phone: "; cin >> phone;
    cout << "City: ";  cin >> city;

    string error = cm.registerCustomer(cnic, pwd, confirm, name, gender, phone, city);
    if (error.empty())
        cout << "Registration successful! You can now log in.\n";
    else
        cout << "Registration failed: " << error << "\n";
}

int main() {
    CustomerManager cm;
    CatalogManager  cat;
    SessionManager  sm;

    cm.load();
    cat.load();

    int choice;
    do {
        printBanner();
        cin >> choice;

        if (choice == 1) doAdminLogin   (cm, cat, sm);
        else if (choice == 2) doCustomerLogin(cm, cat, sm);
        else if (choice == 3) doRegistration (cm);
        else if (choice == 4) cout << "Goodbye!\n";
        else cout << "Invalid choice.\n";

    } while (choice != 4);

    return 0;
}