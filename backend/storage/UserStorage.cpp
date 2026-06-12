#include "UserStorage.h"
#include <fstream>
#include <cstring>

const char* USER_DATA_FILE = "users.dat";

bool UserStorage::getUserByUsername(const char* username, User& outUser) {
    std::ifstream file(USER_DATA_FILE, std::ios::binary);
    if (!file.is_open()) return false;

    User user;
    while (file.read(reinterpret_cast<char*>(&user), sizeof(User))) {
        if (std::strcmp(user.username, username) == 0) {
            outUser = user;
            return true;
        }
    }
    return false;
}

bool UserStorage::addUser(const User& user) {
    std::ofstream file(USER_DATA_FILE, std::ios::binary | std::ios::app);
    if (!file.is_open()) return false;

    file.write(reinterpret_cast<const char*>(&user), sizeof(User));
    return file.good();
}

bool UserStorage::updateUser(const User& updatedUser) {
    std::fstream file(USER_DATA_FILE, std::ios::binary | std::ios::in | std::ios::out);
    if (!file.is_open()) return false;

    User user;
    while (file.read(reinterpret_cast<char*>(&user), sizeof(User))) {
        if (user.id == updatedUser.id) {
            file.seekp(-static_cast<int>(sizeof(User)), std::ios::cur);
            file.write(reinterpret_cast<const char*>(&updatedUser), sizeof(User));
            return true;
        }
    }
    return false;
}

int UserStorage::getNextId() {
    std::ifstream file(USER_DATA_FILE, std::ios::binary);
    if (!file.is_open()) return 1;

    file.seekg(0, std::ios::end);
    std::streampos size = file.tellg();
    
    if (size == 0) return 1;
    
    return static_cast<int>(size / sizeof(User)) + 1;
}