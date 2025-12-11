#pragma once
#include "UserStorage.h"
#include <fstream>

class FileUserStorage : public UserStorage {
private:
    std::string filename;

public:
    FileUserStorage(const std::string& filename);

    bool loadUsers(std::vector<std::shared_ptr<User>>& users, int& nextId) override;
    bool saveUsers(const std::vector<std::shared_ptr<User>>& users, int nextId) override;
    std::string getStorageInfo() const override;
};
