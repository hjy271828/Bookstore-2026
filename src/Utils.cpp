#include "Utils.hpp"
#include "Exception.hpp"
#include <cstring>
#include <set>

bool isDigit(char c) { return (c >= '0' && c <= '9'); }
bool isLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
bool isVisibleChar(char c) { return (c >= 33 && c <= 126); }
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

uint32_t decodeUTF8(const std::string& source, size_t& cursor) {
    if (cursor >= source.size()) {
        throw Error("Invalid");
    }
    unsigned char first_byte = source[cursor];
    int byte_count = 0;
    uint32_t codepoint = 0;
    if (first_byte >= 0x00 && first_byte <= 0x7F) {  // 0xxxxxxx 7位
        byte_count = 1;
        codepoint = first_byte & (0b01111111);
    } else if (first_byte >= 0xC2 &&
               first_byte <= 0xDF) {  // 110xxxxx 10xxxxxx 11位
        byte_count = 2;
        codepoint = first_byte & (0b00011111);
    } else if (first_byte >= 0xE0 &&
               first_byte <= 0xEF) {  // 1110xxxx 10xxxxxx 10xxxxxx 16位
        byte_count = 3;
        codepoint = first_byte & (0b00001111);
    } else if (first_byte >= 0xF0 &&
               first_byte <=
                   0xF4) {  // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx 21位
        byte_count = 4;
        codepoint = first_byte & (0b00000111);
    } else {
        throw Error("Invalid");
    }
    if (source.size() - cursor < byte_count) {
        throw Error("Invalid");
    }
    for (size_t i = 1; i <= byte_count - 1; ++i) {
        unsigned char cur_byte = source[cursor + i];
        if (cur_byte >= 0x80 && cur_byte <= 0xBF) {
            codepoint = (codepoint << 6) + (cur_byte & (0b00111111));
        } else {
            throw Error("Invalid");
        }
    }
    switch (byte_count) {
        case 1:
            if (!(codepoint >= 0x0000 && codepoint <= 0x007F)) {
                throw Error("Invalid");
            }
            break;
        case 2:
            if (!(codepoint >= 0x0080 && codepoint <= 0x07FF)) {
                throw Error("Invalid");
            }
            break;
        case 3:
            if (!(codepoint >= 0x0800 && codepoint <= 0xFFFF)) {
                throw Error("Invalid");
            }
            break;
        case 4:
            if (!(codepoint >= 0x10000 && codepoint <= 0x10FFFF)) {
                throw Error("Invalid");
            }
            break;
        default:
            throw Error("Invalid");
    }
    if (codepoint >= 0xD800 && codepoint <= 0xDFFF) {  // UTF-16
        throw Error("Invalid");
    }
    if (codepoint > 0x10FFFF) {
        throw Error("Invalid");
    }
    cursor += byte_count;
    return codepoint;
}

bool isHanIdeograph(uint32_t codepoint) {
    if (0x3400 <= codepoint && codepoint <= 0x4DBF) {
        return true;
    } else if (0x4E00 <= codepoint && codepoint <= 0x9FFF) {
        return true;
    } else if (0xF900 <= codepoint && codepoint <= 0xFA6D) {
        return true;
    } else if (0xFA70 <= codepoint && codepoint <= 0xFAD9) {
        return true;
    } else if (0x20000 <= codepoint && codepoint <= 0x2A6DF) {
        return true;
    } else if (0x2A700 <= codepoint && codepoint <= 0x2B73F) {
        return true;
    } else if (0x2B740 <= codepoint && codepoint <= 0x2B81E) {
        return true;
    } else if (0x2B820 <= codepoint && codepoint <= 0x2CEAD) {
        return true;
    } else if (0x2CEB0 <= codepoint && codepoint <= 0x2EBE0) {
        return true;
    } else if (0x2EBF0 <= codepoint && codepoint <= 0x2EE5D) {
        return true;
    } else if (0x2F800 <= codepoint && codepoint <= 0x2FA1D) {
        return true;
    } else if (0x30000 <= codepoint && codepoint <= 0x3134A) {
        return true;
    } else if (0x31350 <= codepoint && codepoint <= 0x323AF) {
        return true;
    } else if (0x323B0 <= codepoint && codepoint <= 0x33479) {
        return true;
    } else {
        return false;
    }
}

bool isAllowedSpecialChar(uint32_t codepoint) {
    if (codepoint == 0x00B7 || codepoint == 0x2014 || codepoint == 0xFF08 ||
        codepoint == 0xFF09 || codepoint == 0xFF1A) {
        return true;
    } else {
        return false;
    }
}

bool isValidBookChar(uint32_t codepoint) {
    if (0x21 <= codepoint && codepoint <= 0x7E && codepoint != 0x22) {
        return true;
    }
    if (isHanIdeograph(codepoint)) {
        return true;
    }
    if (isAllowedSpecialChar(codepoint)) {
        return true;
    }
    return false;
}

void validateBookText(const std::string& source) {
    size_t source_size = source.size();
    if (source.empty() || source_size > 240) {
        throw Error("Invalid");
    }
    size_t cursor = 0;
    size_t char_count = 0;
    uint32_t codepoint = 0;
    while (cursor < source_size) {
        codepoint = decodeUTF8(source, cursor);
        if (!isValidBookChar(codepoint)) {
            throw Error("Invalid");
        }
        char_count++;
        if (char_count > 60) {
            throw Error("Invalid");
        }
    }
}