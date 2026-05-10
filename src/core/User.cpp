#include "../../include/core/User.h"
#include <sstream>

User::User(int userId, const std::string &uname, const std::string &fname,
           const std::string &pwdHash, const std::string &userRole)
    : id(userId), username(uname), fullName(fname), passwordHash(pwdHash),
      role(userRole), isActive(true)
{
}

User::User() : id(0), isActive(true) {}

// Getters
int User::getId() const { return id; }
std::string User::getUsername() const { return username; }
std::string User::getFullName() const { return fullName; }
std::string User::getRole() const { return role; }
bool User::getIsActive() const { return isActive; }

// Setters
void User::setUsername(const std::string &uname) { username = uname; }
void User::setFullName(const std::string &fname) { fullName = fname; }
void User::setRole(const std::string &userRole) { role = userRole; }
void User::setIsActive(bool active) { isActive = active; }

// Password methods
void User::setPasswordHash(const std::string &pwdHash) { passwordHash = pwdHash; }
bool User::verifyPassword(const std::string &pwdHash) const
{
    return passwordHash == pwdHash;
}

// Role check helper methods
bool User::isAdmin() const
{
    return role == "admin";
}

bool User::isRegularUser() const
{
    return role == "user";
}

// Serialize user to string
std::string User::serialize() const
{
    std::ostringstream oss;
    oss << id << "|" << username << "|" << fullName << "|"
        << passwordHash << "|" << role << "|" << (isActive ? "1" : "0");
    return oss.str();
}

// Deserialize user from string
bool User::deserialize(const std::string &data)
{
    std::istringstream iss(data);
    std::string token;
    std::vector<std::string> tokens;

    // Split string by delimiter |
    while (std::getline(iss, token, '|'))
    {
        tokens.push_back(token);
    }

    // Must have at least 6 fields: id, username, fullName, passwordHash, role, isActive
    if (tokens.size() < 6)
    {
        std::cout << "Error: insufficient fields in string: " << data << std::endl;
        return false;
    }

    try
    {
        id = std::stoi(tokens[0]);
        username = tokens[1];
        fullName = tokens[2];
        passwordHash = tokens[3];
        role = tokens[4];
        isActive = (tokens[5] == "1");

        std::cout << "Successful deserialization: " << username << ", active=" << isActive << std::endl;
        return true;
    }
    catch (const std::exception &e)
    {
        std::cout << "Deserialization error: " << e.what() << std::endl;
        return false;
    }
}

void User::displayInfo() const
{
    std::cout << "ID: " << id << "\n"
              << "Username: " << username << "\n"
              << "Full Name: " << fullName << "\n"
              << "Role: " << role;

    // Add role description
    if (isAdmin())
    {
        std::cout << " (Administrator)";
    }

    std::cout << "\nActive: " << (isActive ? "Yes" : "No") << "\n";
}

void User::displayShortInfo() const
{
    std::cout << username << " (" << fullName << ") - " << role;
    if (isAdmin())
    {
        std::cout << " [ADMIN]";
    }
    std::cout << "\n";
}