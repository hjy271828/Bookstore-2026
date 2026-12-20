#pragma once

#include <string>

#include "Token.hpp"

class Lexer {
   public:
    TokenStream tokenize(const std::string& line) const;

   private:
    static TokenType matchKeyword(const std::string& text) noexcept;
};