#include "../../include/core/FileUserStorage.h"
#include <iostream>

FileUserStorage::FileUserStorage(const std::string& filename) : filename(filename) {}

bool FileUserStorage::loadUsers(std::vector<std::shared_ptr<User>>& users, int& nextId) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "File '" << filename << "' not found. A new one will be created." << std::endl;
        return false;
    }

    users.clear();

    // Read nextId
    std::string line;
    if (!std::getline(file, line)) {
        std::cout << "Error: file is empty or corrupted" << std::endl;
        file.close();
        return false;
    }

    try {
        nextId = std::stoi(line);
    }
    catch (const std::exception& e) {
        std::cout << "Error reading nextId: " << e.what() << std::endl;
        file.close();
        return false;
    }

    // Read users
    int userCount = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        auto user = std::make_shared<User>();
        if (user->deserialize(line)) {
            users.push_back(user);
            userCount++;
        }
        else {
            std::cout << "Error deserializing user: " << line << std::endl;
        }
    }

    file.close();
    std::cout << "Loaded users from file: " << userCount << std::endl;
    return true;
}

bool FileUserStorage::saveUsers(const std::vector<std::shared_ptr<User>>& users, int nextId) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "ERROR: Failed to open file '" << filename << "' for writing" << std::endl;
        return false;
    }

    // Save nextId as first line
    file << nextId << std::endl;

    // Save each user
    for (const auto& user : users) {
        file << user->serialize() << std::endl;
    }

    file.close();

    if (file.fail()) {
        std::cout << "Error saving file '" << filename << "'" << std::endl;
        return false;
    }

    std::cout << "Saved users to file: " << users.size() << std::endl;
    return true;
}

std::string FileUserStorage::getStorageInfo() const {
    return "File storage: " + filename;
}