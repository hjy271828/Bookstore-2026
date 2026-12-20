#pragma once
#include "UsersManager.hpp"
#include "Lexer.hpp"
#include <iostream>
#include <vector>
class Server {
   private:
    UsersManager users_manager_{};
    Lexer Lexer_{};
    void dispatch(TokenStream& tokens);

   public:
    Server() {}
    UsersManager& user();
    void run();
};