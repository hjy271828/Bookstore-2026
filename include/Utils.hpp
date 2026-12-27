#pragma once
#include <cstdint>
#include "Type.hpp"

bool isDigit(char c);
bool isLetter(char c);
bool isVisibleChar(char c);
bool isIdentifierChar(char c);

FixedString<30> parseUserID(const std::string& source);
FixedString<30> parsePassword(const std::string& source);
FixedString<30> parseUsername(const std::string& source);
FixedString<20> parseISBN(const std::string& source);
FixedString<240> parseBookName(const std::string& source);
FixedString<240> parseAuthor(const std::string& source);
FixedString<240> parseKeyword(const std::string& source);
size_t parseQuantity(const std::string& source);
size_t parseCount(const std::string& source);
size_t parseMoney(const std::string& source);
int parsePrivilege(const std::string& source);

std::vector<FixedString<240>> splitKeywords(const FixedString<240>& keywords);

std::string formatMoney(size_t money);

std::string commandTypeToString(CommandType type);

std::string addZeroToNumber(size_t number, int length);

uint32_t decodeUTF8(const std::string& source, size_t& cursor);
bool isHanIdeograph(uint32_t codepoint);
bool isAllowedSpecialChar(uint32_t codepoint);
bool isValidBookChar(uint32_t codepoint);
void validateBookText(const std::string& source);