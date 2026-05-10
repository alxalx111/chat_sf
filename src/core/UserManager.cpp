#include "../../include/core/UserManager.h"
#include "../../include/core/UserStorageFactory.h"
#include "../../include/utils/utils.h"
#include <iostream>

UserManager::UserManager() : nextId(1) {}

bool UserManager::addUser(const std::string &username, const std::string &fullName,
                          const std::string &passwordHash, const std::string &role)
{
    for (const auto &user : users)
    {
        if (user->getUsername() == username)
        {
            return false;
        }
    }

    auto newUser = std::make_shared<User>(nextId++, username, fullName, passwordHash, role);
    users.push_back(newUser);
    return true;
}

std::shared_ptr<User> UserManager::getUserById(int id) const
{
    for (const auto &user : users)
    {
        if (user->getId() == id)
        {
            return user;
        }
    }
    return nullptr;
}

std::shared_ptr<User> UserManager::getUserByUsername(const std::string &username) const
{
    for (const auto &user : users)
    {
        if (user->getUsername() == username)
        {
            return user;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<User>> UserManager::getUsersByFullName(const std::string &fullName) const
{
    std::vector<std::shared_ptr<User>> result;
    for (const auto &user : users)
    {
        if (user->getFullName() == fullName)
        {
            result.push_back(user);
        }
    }
    return result;
}

bool UserManager::deleteUser(int id)
{
    for (auto it = users.begin(); it != users.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            users.erase(it);
            return true;
        }
    }
    return false;
}

std::vector<std::shared_ptr<User>> UserManager::getAllUsers() const
{
    return users;
}

std::vector<std::shared_ptr<User>> UserManager::getUsersByRole(const std::string &role) const
{
    std::vector<std::shared_ptr<User>> result;
    for (const auto &user : users)
    {
        if (user->getRole() == role)
        {
            result.push_back(user);
        }
    }
    return result;
}

std::shared_ptr<User> UserManager::authenticate(const std::string &username,
                                                const std::string &passwordHash)
{
    auto user = getUserByUsername(username);
    if (user && user->verifyPassword(passwordHash) && user->getIsActive())
    {
        return user;
    }
    return nullptr;
}

size_t UserManager::getUserCount() const
{
    return users.size();
}

bool UserManager::updateUser(int id, const std::string &newUsername, const std::string &newFullName,
                             const std::string &newRole)
{
    auto user = getUserById(id);
    if (!user)
        return false;

    if (newUsername != user->getUsername())
    {
        for (const auto &u : users)
        {
            if (u->getUsername() == newUsername && u->getId() != id)
            {
                return false;
            }
        }
    }

    user->setUsername(newUsername);
    user->setFullName(newFullName);
    user->setRole(newRole);
    return true;
}

bool UserManager::updateFullName(int id, const std::string &newFullName)
{
    auto user = getUserById(id);
    if (!user)
        return false;

    user->setFullName(newFullName);
    return true;
}

bool UserManager::initializeStorage(const std::string &storageType, const std::string &connectionString)
{
    try
    {
        storage = UserStorageFactory::createStorage(storageType, connectionString);

        if (storage->loadUsers(users, nextId))
        {
            std::cout << "User database loaded (" << getUserCount() << " users)\n";
        }
        else
        {
            std::cout << "New user database created\n";
            // Create default admin
            addUser("admin", "Administrator", simpleHash("admin"), "admin");
            saveUsers();
        }

        std::cout << "Using: " << getStorageInfo() << std::endl;
        return true;
    }
    catch (const std::exception &e)
    {
        std::cout << "Storage initialization error: " << e.what() << std::endl;
        return false;
    }
}

bool UserManager::saveUsers()
{
    if (!storage)
    {
        std::cout << "Error: storage not initialized" << std::endl;
        return false;
    }

    return storage->saveUsers(users, nextId);
}

void UserManager::setStorage(std::unique_ptr<UserStorage> newStorage)
{
    storage = std::move(newStorage);
}

std::string UserManager::getStorageInfo() const
{
    return storage ? storage->getStorageInfo() : "No storage initialized";
}