#pragma once

#include <memory>
#include "User.h"
#include "UserManager.h"
#include "../../include/utils/utils.h"

class AuthManager {
public:
    AuthManager(UserManager& userManager);

    bool registerNewUser();
    bool loginUser(std::shared_ptr<User>& loggedInUser);

private:
    UserManager& userManager_;

    std::string getValidUsername();
    std::string getValidFullName();
    std::string getValidPassword();
    bool confirmPassword(const std::string& password);
};


