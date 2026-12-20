#pragma once
#include "UsersManager.hpp"
#include <iostream>
#include <vector>
class Server {
   private:
    UsersManager users_manager_{};

   public:
    UsersManager& user();
    void run();
    void dispatch(std::vector<std::string> tokens);
};