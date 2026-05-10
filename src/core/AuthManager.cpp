#include "../../include/core/AuthManager.h"
#include "../../include/gui/UIManager.h"

AuthManager::AuthManager(UserManager& userManager)
    : userManager_(userManager) {
}

bool AuthManager::registerNewUser() {
    UIManager::showRegistrationHeader();

    std::string username = getValidUsername();
    std::string fullName = getValidFullName();
    std::string password = getValidPassword();

    if (!confirmPassword(password)) {
        UIManager::showErrorMessage("Registration cancelled: passwords do not match!");
        return false;
    }

    // Register new user
    if (userManager_.addUser(username, fullName, simpleHash(password))) {
        UIManager::showSuccessMessage("User successfully registered!");

        // Save all users via UserManager
        if (userManager_.saveUsers()) {
            UIManager::showSuccessMessage("Data saved");
        }
        else {
            UIManager::showErrorMessage("Data saving failed!");
        }
        return true;
    }
    else {
        UIManager::showErrorMessage("User registration failed!");
        return false;
    }
}

bool AuthManager::loginUser(std::shared_ptr<User>& loggedInUser) {
    UIManager::showLoginHeader();

    std::string username = UIManager::getInputLine("Enter username: ");
    std::string password = UIManager::getInputLine("Enter password: ");

    if (username.empty() || password.empty()) {
        UIManager::showErrorMessage("All fields must be filled!");
        return false;
    }

    // Authenticate user
    loggedInUser = userManager_.authenticate(username, simpleHash(password));

    if (loggedInUser) {
        UIManager::showSuccessMessage("Authorization successful!");
        return true;
    }
    else {
        UIManager::showErrorMessage("Invalid username or password!");
        return false;
    }
}

std::string AuthManager::getValidUsername() {
    while (true) {
        std::string username = UIManager::getInputLine("Enter username (3-20 characters, only letters/digits/_): ");

        if (!isValidUsername(username)) {
            UIManager::showErrorMessage("Invalid username format!");
            std::cout << " - Must be 3 to 20 characters\n";
            std::cout << " - Only letters, digits and _\n";
            continue;
        }

        if (userManager_.getUserByUsername(username)) {
            UIManager::showErrorMessage("Username already taken!");
        }
        else {
            return username;
        }
    }
}

std::string AuthManager::getValidFullName() {
    while (true) {
        std::string fullName = UIManager::getInputLine("Enter full name (cannot be empty): ");

        if (fullName.empty()) {
            UIManager::showErrorMessage("Full name cannot be empty!");
        }
        else {
            return fullName;
        }
    }
}

std::string AuthManager::getValidPassword() {
    while (true) {
        std::string password = UIManager::getInputLine("Enter password (minimum 6 characters): ");

        if (!isValidPassword(password)) {
            UIManager::showErrorMessage("Password too short! Minimum 6 characters.");
        }
        else {
            return password;
        }
    }
}

bool AuthManager::confirmPassword(const std::string& password) {
    std::string passwordConfirm = UIManager::getInputLine("Confirm password: ");
    return password == passwordConfirm;
}