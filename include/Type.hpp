#pragma once
#include <string>
#include <cstddef>

template <int capacity>
class FixedString {
   private:
    char str[capacity + 1];

   public:
    FixedString();
    FixedString(std::string input_str);
    void operator=(std::string input_str) const;
    bool operator==(std::string another) const;
    bool operator==(const FixedString& another) const;
    bool operator!=(const FixedString& another) const;
    bool operator<(const FixedString& another) const;
    bool operator>(const FixedString& another) const;
    bool operator>=(const FixedString& another) const;
    bool operator<=(const FixedString& another) const;
    int size();
};

struct User {
    FixedString<32> userID;
    FixedString<32> password;
    FixedString<32> username;
    int privilege;
};

struct book {
    FixedString<24> isbn;
    FixedString<64> bookName;
    FixedString<64> author;
    FixedString<64> keyword;
    size_t price;  // 原始价格乘100
    int inventory;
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
    LOG_REPORT_EMPLOYEE
};

struct Transaction {
    size_t opNo;
    size_t userNo;
    FixedString<32> userID;
    FixedString<24> isbn;
    CommandType type;
    size_t quantity;
    size_t totalCost;  // 这里是原始金额乘上100
    size_t incomeSum;
    size_t expenseSum;
};


struct Operation {
    size_t opNo;
    FixedString<32> userID;
    FixedString<24> isbn;
    int privilege;
    CommandType command_type;
    FixedString<64> target;
    FixedString<256> args;
    bool success;
};

struct Session {
    int userNo;
    FixedString<32> userID;
    int privilege;
    int bookNo = -1;
};