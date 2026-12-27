#pragma once
#include <optional>
#include <string>
#include <cstddef>
#include <variant>
#include "Token.hpp"

template <int capacity>
class FixedString {
    friend std::ostream& operator<<(std::ostream& out,
                                    const FixedString<capacity>& FixedStr) {
        out << FixedStr.str;
        return out;
    }

   private:
    char str[capacity + 1];

   public:
    FixedString();
    FixedString(const std::string& input_str);
    FixedString(const Token& token);
    void operator=(const std::string& input_str);
    bool operator==(const std::string& another) const;
    bool operator==(const FixedString& another) const;
    bool operator!=(const FixedString& another) const;
    bool operator<(const FixedString& another) const;
    bool operator>(const FixedString& another) const;
    bool operator>=(const FixedString& another) const;
    bool operator<=(const FixedString& another) const;
    char& operator[](std::size_t i);
    const char& operator[](std::size_t i) const;
    FixedString subFixedStr(int start, int length) const;
    std::string toString() const;
    int size() const;
};

struct User {
    FixedString<30> userID;
    FixedString<30> password;
    FixedString<30> username;
    int privilege;
};

struct Book {
    FixedString<20> isbn{};
    FixedString<240> bookName{};
    FixedString<240> author{};
    FixedString<240> keyword{};
    size_t price = 0;  // 原始价格乘100
    size_t inventory = 0;
};

struct BookChanges {
    std::optional<FixedString<20>> isbn;
    std::optional<FixedString<240>> bookName;
    std::optional<FixedString<240>> author;
    std::optional<FixedString<240>> keyword;
    std::optional<size_t> price;
};

enum class BookFilterType { ALL, ISBN, BOOKNAME, AUTHOR, KEYWORD, PRICE };
struct BookFilter {
    BookFilterType filterType;
    std::variant<FixedString<20>, FixedString<240>> value;
};

enum CommandType {
    QUIT,
    EXIT,

    USER_SU,
    USER_LOGOUT,
    USER_REGISTER,
    USER_PASSWD,
    USER_USERADD,
    USER_DELETE,

    BOOK_SHOW,
    BOOK_BUY,
    BOOK_SELECT,
    BOOK_MODIFY,
    BOOK_IMPORT,

    LOG_SHOW_FINANCE,
    LOG_SHOW,
    LOG_REPORT_FINANCE,
    LOG_REPORT_EMPLOYEE,

    UNKNOWN
};

struct Transaction {
    size_t opNo;
    FixedString<30> userID;
    FixedString<20> isbn;
    CommandType type;
    size_t quantity;
    size_t totalCost;  // 这里是原始金额乘上100
    size_t incomeSum;
    size_t expenseSum;
};


struct Operation {
    size_t opNo;
    FixedString<30> userID;
    int privilege;
    CommandType type;
    FixedString<240> target;
    FixedString<256> args;
    bool success = false;
    size_t timestamp;
};

struct Session {
    int userNo;
    FixedString<30> userID;
    int privilege;
    int bookNo = -1;
};