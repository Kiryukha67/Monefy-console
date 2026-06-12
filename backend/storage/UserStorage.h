#pragma once
#include "../models/User.h"

class UserStorage {
public:
    bool getUserByUsername(const char* username, User& outUser);
    bool addUser(const User& user);
    bool updateUser(const User& updatedUser);
    int getNextId();
};