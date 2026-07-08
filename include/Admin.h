#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "FileManager.h"

class Admin {
private:
    FileManager& fileManager;
    bool loggedIn;

public:
    explicit Admin(FileManager& fm);

    bool login(const std::string& password);
    void logout();
    bool isLoggedIn() const;
    bool changePassword(const std::string& oldPassword, const std::string& newPassword);
};

#endif
