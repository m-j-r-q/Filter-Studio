#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include <string>

class SessionManager {
private:
    const std::string fileName = "data/sessions.txt";

public:
    void logSession(const std::string& cnic, const std::string& filters, const std::string& outputFile);

    void showUserSessions(const std::string& cnic) const;

    void showAllSessions() const;

    int countUserSessions(const std::string& cnic) const;
};

#endif