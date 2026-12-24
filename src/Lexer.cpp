#include "Lexer.hpp"
#include "Exception.hpp"

#include <string>
#include <unordered_map>
#include <vector>

const std::unordered_map<std::string, TokenType> TABLE = {
    {"quit", TokenType::QUIT},
    {"exit", TokenType::EXIT},
    {"su", TokenType::SU},
    {"logout", TokenType::LOGOUT},
    {"register", TokenType::REGISTER},
    {"passwd", TokenType::PASSWD},
    {"useradd", TokenType::USERADD},
    {"delete", TokenType::DELETE},
    {"show", TokenType::SHOW},
    {"buy", TokenType::BUY},
    {"select", TokenType::SELECT},
    {"modify", TokenType::MODIFY},
    {"import", TokenType::IMPORT},
    {"log", TokenType::LOG},
    {"report", TokenType::REPORT}};

TokenStream Lexer::tokenize(const std::string& line) const {
    std::vector<Token> tokens;
    int column = 0;
    bool is_first_token = true;
    while (column < line.size()) {
        char ch = line[column];
        if (std::isspace(static_cast<int>(ch))) {
            if (ch != ' ') {
                throw Error("Invalid");
            }
            ++column;
            continue;
        }

        int start = column;
        ++column;
        while (column < line.size() &&
               !std::isspace(static_cast<int>(line[column]))) {
            ++column;
        }
        std::string text = line.substr(start, column - start);
        if (is_first_token) {
            TokenType type = matchKeyword(text);
            tokens.push_back(Token{type, text, start});
            is_first_token = false;
        } else {
            tokens.push_back(Token{TokenType::STRING, text, start});
        }
    }
    return TokenStream(std::move(tokens));
}

TokenType Lexer::matchKeyword(const std::string& text) noexcept {
    auto it = TABLE.find(text);
    if (it != TABLE.end()) {
        return it->second;
    }
    return TokenType::UNKNOWN;
}