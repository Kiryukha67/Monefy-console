#include "AuthService.h"
#include <cstring>

AuthService::AuthService() : currentUser(nullptr) {}

AuthService::~AuthService() {
    delete currentUser;
}

bool AuthService::registerUser(const char* username, const char* password, const char* secretWord) {
    User existing;
    if (userStorage.getUserByUsername(username, existing)) {
        return false; 
    }

    User newUser;
    newUser.id = userStorage.getNextId();
    std::strncpy(newUser.username, username, sizeof(newUser.username) - 1);
    newUser.username[sizeof(newUser.username) - 1] = '\0';
    
    std::strncpy(newUser.password, password, sizeof(newUser.password) - 1);
    newUser.password[sizeof(newUser.password) - 1] = '\0';
    
    std::strncpy(newUser.secretWord, secretWord, sizeof(newUser.secretWord) - 1);
    newUser.secretWord[sizeof(newUser.secretWord) - 1] = '\0';

    return userStorage.addUser(newUser);
}

bool AuthService::resetPassword(const std::string& username, const std::string& secretWord, const std::string& newPassword) {
    User user;
    if (userStorage.getUserByUsername(username.c_str(), user)) {
        if (std::strcmp(user.secretWord, secretWord.c_str()) == 0) {
            std::strncpy(user.password, newPassword.c_str(), sizeof(user.password) - 1);
            user.password[sizeof(user.password) - 1] = '\0';
            
            return userStorage.updateUser(user);
        }
    }
    return false;
}

bool AuthService::login(const char* username, const char* password) {
    User user;
    if (userStorage.getUserByUsername(username, user)) {
        if (std::strcmp(user.password, password) == 0) {
            currentUser = new User(user);
            return true;
        }
    }
    return false;
}

void AuthService::logout() {
    delete currentUser;
    currentUser = nullptr;
}

User* AuthService::getCurrentUser() {
    return currentUser;
}