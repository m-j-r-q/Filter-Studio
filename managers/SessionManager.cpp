#include "SessionManager.h"
#include <fstream>
#include <iostream>
#include <ctime>


using namespace std;

void SessionManager::logSession(const string& cnic, const string& filters, const string& outputFile) {

    try {
        ofstream file(fileName, ios::app);
        if (!file.is_open()) throw runtime_error("Cannot open sessions.txt");

        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", localtime(&now));

        file << cnic << "|" << buf << "|" << filters << "|" << outputFile << "\n";
    } catch (const exception& e) {
        cerr << "[SessionManager] Log error: " << e.what() << "\n";
    }
}

void SessionManager::showUserSessions(const string& cnic) const {
    try {
        ifstream file(fileName);
        if (!file.is_open()) { cout << "No session history found.\n"; return; }

        string line;
        bool found = false;
        cout << "\n-------Session History-------------------------------------------------\n";
        while (getline(file, line)) {
            if (line.substr(0, cnic.size()) == cnic) {
                cout << "  " << line << "\n";
                found = true;
            }
        }
        if (!found) cout << "  No sessions recorded yet.\n";
        cout << "--------------------------------------------------------\n";
    } catch (const exception& e) {
        cerr << "[SessionManager] Read error: " << e.what() << "\n";
    }
}

void SessionManager::showAllSessions() const {
    try {
        ifstream file(fileName);
        if (!file.is_open()) { cout << "No sessions recorded.\n"; return; }

        string line;
        cout << "\n-----All Sessions---------------------------------------------------\n";
        while (getline(file, line))
            if (!line.empty()) cout << "  " << line << "\n";
        cout << "--------------------------------------------------------\n";
    } catch (const exception& e) {
        cerr << "[SessionManager] Read error: " << e.what() << "\n";
    }
}

int SessionManager::countUserSessions(const string& cnic) const {
    int count = 0;
    try {
        ifstream file(fileName);
        string line;
        while (getline(file, line))
            if (!line.empty() && line.substr(0, cnic.size()) == cnic)
                count++;
    } catch (...) {}
    return count;
}
