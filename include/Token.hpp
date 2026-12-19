#pragma once
#include <vector>
#include <string>

enum class TokenType {
    QUIT,
    EXIT,

    SU,
    LOGOUT,
    REGISTER,
    PASSWD,
    USERADD,
    DELETE,

    SHOW,
    BUY,
    SELECT,
    MODIFY,
    IMPORT,

    FINANCE,
    LOG,
    REPORT,
    EMPLOYEE,

    STRING,

    UNKNOWN
};

struct Token {
    TokenType type{TokenType::UNKNOWN};
    std::string text{};
    int column{0};
};

class TokenStream {
   public:
    TokenStream() = default;
    explicit TokenStream(std::vector<Token>&& tokens);

    const Token* peek() const;
    const Token* get();
    bool empty() const;
    void reset();

    int position() const;
    int size() const;

    void push(Token&& token);
    const std::vector<Token>& data() const;

   private:
    std::vector<Token> tokens_{};
    int cursor_{0};
};