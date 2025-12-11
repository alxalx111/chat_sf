#pragma once
#include "UserStorage.h"

class DatabaseUserStorage : public UserStorage {
private:
    std::string connectionString;

public:
    DatabaseUserStorage(const std::string& connectionString);

    bool loadUsers(std::vector<std::shared_ptr<User>>& users, int& nextId) override;
    bool saveUsers(const std::vector<std::shared_ptr<User>>& users, int nextId) override;
    std::string getStorageInfo() const override;
};