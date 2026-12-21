#pragma once
#include "UsersManager.hpp"
#include "BooksManager.hpp"
#include "Lexer.hpp"
#include <iostream>
#include <vector>
class Server {
   private:
    UsersManager users_manager_{};
    BooksManager books_manager_{};
    Lexer Lexer_{};
    void dispatch(TokenStream& tokens);

   public:
    Server() {}
    UsersManager& user();
    BooksManager& book();
    void run();
};