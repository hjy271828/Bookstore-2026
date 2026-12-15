#pragma once
#include <string>
#include "Type.hpp"

class UsersManager {
   private:
   public:
    void login(std::string userID, std::string password);
    void logout();
    void add(User user);
    void changePassword(std::string userID, std::string CurrentPassword,
                        std::string NewPassword);
    void remove(std::string userID);
};