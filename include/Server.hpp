#pragma once
#include "UsersManager.hpp"
#include "BooksManager.hpp"
#include "LogManager.hpp"
#include "Lexer.hpp"
#include <iostream>
#include <vector>
class Server {
   private:
    UsersManager users_manager_{};
    BooksManager books_manager_{};
    LogManager logs_manager_{};
    Lexer Lexer_{};
    void dispatch(TokenStream& tokens, Operation& operation);

   public:
    Server() {}
    UsersManager& user();
    BooksManager& book();
    LogManager& log();
    void run(std::istream& input = std::cin);
};
