#include "Utils.hpp"
#include "Exception.hpp"
#include <cstring>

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