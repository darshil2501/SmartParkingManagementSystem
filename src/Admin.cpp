#include "Admin.h"

Admin::Admin(FileManager& fm) : fileManager(fm), loggedIn(false) {}

bool Admin::login(const std::string& password) {
    std::string stored = fileManager.loadAdminPassword();
    if (password == stored) {
        loggedIn = true;
        return true;
    }
    return false;
}

void Admin::logout() {
    loggedIn = false;
}

bool Admin::isLoggedIn() const {
    return loggedIn;
}

bool Admin::changePassword(const std::string& oldPassword, const std::string& newPassword) {
    std::string stored = fileManager.loadAdminPassword();
    if (oldPassword != stored) {
        return false;
    }
    fileManager.saveAdminPassword(newPassword);
    return true;
}
