#pragma once
#include "UserStorage.h"
#include "FileUserStorage.h"
#include "DatabaseUserStorage.h"
#include <memory>

class UserStorageFactory {
public:
    static std::unique_ptr<UserStorage> createStorage(const std::string& storageType,
        const std::string& connectionString) {
        if (storageType == "file") {
            return std::make_unique<FileUserStorage>(connectionString);
        }
        else if (storageType == "db") {
            return std::make_unique<DatabaseUserStorage>(connectionString);
        }
        else {
            throw std::invalid_argument("Unknown storage type: " + storageType);
        }
    }
};
