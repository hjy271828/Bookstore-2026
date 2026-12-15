#pragma once
#include <cstddef>

struct User {
    char userID[32];
    char password[32];
    char username[32];
};

struct book {
    char isbn[24];
    char bookName[64];
    char author[64];
    char keyword[64];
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

    LOG_SHOW_INANCE,
    LOG_SHOW,
    LOG_REPORT_FINANCE,
    LOG_REPORT_EMPLOYEE
};

struct Transaction {
    size_t opNo;
    size_t userNo;
    char userID[32];
    char isbn[24];
    CommandType type;
    size_t quantity;
    size_t totalCost;  // 这里是原始金额乘上100
    size_t incomeSum;
    size_t expenseSum;
};


struct Operation {
    size_t opNo;
    char userID[32];
    char isbn[24];
    int privilege;
    CommandType command_type;
    char target[64];
    char args[256];
    bool success;
};