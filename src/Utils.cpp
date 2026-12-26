#include "Utils.hpp"
#include "Exception.hpp"
#include <cstring>
#include <set>

bool isDigit(char c) { return (c >= '0' && c <= '9'); }
bool isLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
bool isVisibleChar(char c) { return (c >= 32 && c <= 126); }
bool isIdentifierChar(char c) {
    return isDigit(c) || isLetter(c) || (c == '_');
}

FixedString<30> parseUserID(const std::string& source) {
    int length = source.length();
    if (length > 30 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if (!isIdentifierChar(source[i])) {
            throw Error("Invalid");
        }
    }
    return FixedString<30>(source);
}
FixedString<30> parsePassword(const std::string& source) {
    int length = source.length();
    if (length > 30 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if (!isIdentifierChar(source[i])) {
            throw Error("Invalid");
        }
    }
    return FixedString<30>(source);
}
FixedString<30> parseUsername(const std::string& source) {
    int length = source.length();
    if (length > 30 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if (!isVisibleChar(source[i])) {
            throw Error("Invalid");
        }
    }
    return FixedString<30>(source);
}
FixedString<20> parseISBN(const std::string& source) {
    int length = source.length();
    if (length > 20 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if (!isVisibleChar(source[i])) {
            throw Error("Invalid");
        }
    }
    return FixedString<20>(source);
}
FixedString<60> parseBookName(const std::string& source) {
    int length = source.length();
    if (length > 60 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if ((!isVisibleChar(source[i])) || source[i] == '"') {
            throw Error("Invalid");
        }
    }
    return FixedString<60>(source);
}
FixedString<60> parseAuthor(const std::string& source) {
    int length = source.length();
    if (length > 60 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if ((!isVisibleChar(source[i])) || source[i] == '"') {
            throw Error("Invalid");
        }
    }
    return FixedString<60>(source);
}
FixedString<60> parseKeyword(const std::string& source) {
    int length = source.length();
    if (length > 60 || length == 0) {
        throw Error("Invalid");
    }
    if (source[0] == '|' || source[length - 1] == '|') {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if ((!isVisibleChar(source[i])) || source[i] == '"') {
            throw Error("Invalid");
        }
    }
    for (int i = 0; i < length - 1; ++i) {
        if (source[i] == '|' && source[i + 1] == '|') {
            throw Error("Invalid");
        }
    }
    std::vector<FixedString<60>> splited_keywords = splitKeywords(source);
    std::set<FixedString<60>> splited_keywords_set;
    int splited_cnt = splited_keywords.size();
    for (int i = 0; i < splited_cnt; ++i) {
        splited_keywords_set.insert(splited_keywords[i]);
    }
    if (splited_keywords_set.size() < splited_keywords.size()) {
        throw Error("Invalid");
    }
    return FixedString<60>(source);
}
size_t parseQuantity(const std::string& source) {
    int length = source.length();
    if (length > 10 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if (!isDigit(source[i])) {
            throw Error("Invalid");
        }
    }
    size_t parsed_quantity = 0;
    for (int i = 0; i < length; ++i) {
        parsed_quantity = parsed_quantity * 10 + (source[i] - '0');
    }
    if (parsed_quantity > 2147483647 || parsed_quantity == 0) {
        throw Error("Invalid");
    }
    return parsed_quantity;
}

size_t parseCount(const std::string& source) {
    int length = source.length();
    if (length > 10 || length == 0) {
        throw Error("Invalid");
    }
    for (int i = 0; i < length; ++i) {
        if (!isDigit(source[i])) {
            throw Error("Invalid");
        }
    }
    size_t parsed_count = 0;
    for (int i = 0; i < length; ++i) {
        parsed_count = parsed_count * 10 + (source[i] - '0');
    }
    if (parsed_count > 2147483647) {
        throw Error("Invalid");
    }
    return parsed_count;
}

size_t parseMoney(const std::string& source) {
    size_t money = 0;
    int length = source.length();
    if (length > 13 || length == 0) {
        throw Error("Invalid");
    }
    int dot_pos = length;
    for (int i = 0; i < length; ++i) {
        if (source[i] == '.') {
            if (dot_pos != length) {
                throw Error("Invalid");
            }
            dot_pos = i;
        }
        if ((!isDigit(source[i])) && source[i] != '.') {
            throw Error("Invalid");
        }
    }
    if (dot_pos == 0) {
        throw Error("Invalid");
    }
    if (dot_pos != length &&
        (length - dot_pos < 2 || length - dot_pos > 3)) {  // 只可能是 2，3
        throw Error("Invalid");
    }
    for (int i = 0; i < dot_pos; ++i) {
        money = money * 10 + (source[i] - '0');
    }
    money *= 100;
    if (dot_pos + 1 < length) {
        money += 10 * (source[dot_pos + 1] - '0');
    }
    if (dot_pos + 2 < length) {
        money += source[dot_pos + 2] - '0';
    }
    return money;
}
int parsePrivilege(const std::string& source) {
    if (source.length() > 1 || source.length() == 0) {
        throw Error("Invalid");
    }
    switch (source[0]) {
        case '0':
            return 0;
        case '1':
            return 1;
        case '3':
            return 3;
        case '7':
            return 7;
        default:
            throw Error("Invalid");
    }
}

std::vector<FixedString<60>> splitKeywords(const FixedString<60>& keywords) {
    std::vector<FixedString<60>> splited;
    int length = keywords.size();
    int cursor = 0;
    while (cursor < length) {
        if (keywords[cursor] == '|') {
            ++cursor;
        }
        int start = cursor;
        while (cursor < length && keywords[cursor] != '|') {
            ++cursor;
        }
        splited.push_back(keywords.subFixedStr(start, cursor - start));
    }
    return splited;
}

std::string formatMoney(size_t money) {
    std::string result;
    size_t part_1 = money / 100;
    size_t part_2 = money % 100;
    result += std::to_string(part_1);
    result += ".";
    if (part_2 < 10) {
        result += "0";
    }
    result += std::to_string(part_2);
    return result;
}

std::string commandTypeToString(CommandType type) {
    switch (type) {
        case CommandType::USER_SU:
            return "su";
        case CommandType::USER_LOGOUT:
            return "logout";
        case CommandType::USER_REGISTER:
            return "register";
        case CommandType::USER_PASSWD:
            return "passwd";
        case CommandType::USER_USERADD:
            return "useradd";
        case CommandType::USER_DELETE:
            return "delete";
        case CommandType::BOOK_SELECT:
            return "select";
        case CommandType::BOOK_MODIFY:
            return "modify";
        case CommandType::BOOK_IMPORT:
            return "import";
        case CommandType::BOOK_BUY:
            return "buy";
        case CommandType::BOOK_SHOW:
            return "show";
        case CommandType::LOG_SHOW_FINANCE:
            return "show finance";
        case CommandType::LOG_REPORT_FINANCE:
            return "report finance";
        case CommandType::LOG_REPORT_EMPLOYEE:
            return "report employee";
        case CommandType::LOG_SHOW:
            return "log";
        case CommandType::UNKNOWN:
            return "unknown";
        case CommandType::EXIT:
            return "exit";
        case CommandType::QUIT:
            return "QUIT";
        default:
            throw Error("Invalid");
    }
}

std::string addZeroToNumber(size_t number, int length) {
    std::string result = std::to_string(number);
    if (result.length() > length) {
        throw Error("Invalid");
    }
    result = std::string(length - result.length(), '0') + result;
    return result;
}