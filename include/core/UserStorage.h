#pragma once
#include "User.h"
#include <memory>
#include <vector>
#include <string>

class UserStorage {
public:
    virtual ~UserStorage() = default;

    virtual bool loadUsers(std::vector<std::shared_ptr<User>>& users, int& nextId) = 0;
    virtual bool saveUsers(const std::vector<std::shared_ptr<User>>& users, int nextId) = 0;
    virtual std::string getStorageInfo() const = 0;
};