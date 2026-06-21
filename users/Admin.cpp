#include "Admin.h"
#include <iostream>

using namespace std;

Admin::Admin(const string& cnic, CustomerManager& cm, CatalogManager&  cat, SessionManager&  sm) : User(cnic), cm(cm), cat(cat), sm(sm) {}

void Admin::menu() {
    int choice;
    do {
        cout << "\n+------------------------------------------+\n";
        cout <<   "|      ADMIN PANEL : Image Filter Studio   |\n";
        cout <<   "+------------------------------------------+\n";
        cout <<   "|  1. Manage Filter Catalog                |\n";
        cout <<   "|  2. Manage Customers                     |\n";
        cout <<   "|  3. View All Sessions                    |\n";
        cout <<   "|  4. Logout                               |\n";
        cout <<   "+------------------------------------------+\n";
        cout << "Choice: ";
        cin >> choice;

        if      (choice == 1) manageCatalog();
        else if (choice == 2) manageCustomers();
        else if (choice == 3) sm.showAllSessions();

    } while (choice != 4);
}

void Admin::manageCatalog() {
    cat.load();
    cat.display();

    cout << "\nEnter filter ID to toggle (0 to cancel): ";
    string id;
    cin >> id;
    if (id == "0") return;

    if (cat.isEnabled(id)) {
        cat.disable(id);
        cout << "Filter " << id << " disabled.\n";
    } else {
        cat.enable(id);
        cout << "Filter " << id << " enabled.\n";
    }
}

void Admin::manageCustomers() {
    int choice;
    cout << "\n------Customer Management---------------------------\n";
    cout << "  1. View all customers\n";
    cout << "  2. Search by CNIC\n";
    cout << "  3. Search by name\n";
    cout << "  4. Block customer\n";
    cout << "  5. Delete customer\n";
    cout << "  0. Back\n";
    cout << "Choice: ";
    cin >> choice;

    string input;
    cm.load();

    if (choice == 1) {
        cm.displayAll();
    } else if (choice == 2) {
        cout << "Enter CNIC: "; cin >> input;
        Customer* c = cm.findByCNIC(input);
        if (c) cout << c->toFileString() << "\n";
        else   cout << "Not found.\n";
    } else if (choice == 3) {
        cout << "Enter name (partial ok): "; cin >> input;
        Customer* c = cm.findByName(input);
        if (c) cout << c->toFileString() << "\n";
        else   cout << "Not found.\n";
    } else if (choice == 4) {
        cout << "Enter CNIC to block: "; cin >> input;
        cm.blockCustomer(input);
    } else if (choice == 5) {
        cout << "Enter CNIC to delete: "; cin >> input;
        cm.deleteCustomer(input);
    }
}