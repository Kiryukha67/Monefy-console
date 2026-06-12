#pragma once
#include "../models/User.h"
#include "../storage/UserStorage.h"
#include <string>

class AuthService {
private:
    UserStorage userStorage;
    User* currentUser;

public:
    AuthService();
    ~AuthService();

    bool registerUser(const char* username, const char* password, const char* secretWord);
    bool login(const char* username, const char* password);
    bool resetPassword(const std::string& username, const std::string& secretWord, const std::string& newPassword);
    void logout();
    User* getCurrentUser();
};