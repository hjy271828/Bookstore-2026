#pragma once
#include "Type.hpp"

bool isDigit(char c);
bool isLetter(char c);
bool isVisibleChar(char c);
bool isIdentifierChar(char c);
FixedString<30> parseUserID(const std::string& source);
FixedString<30> parsePassword(const std::string& source);
FixedString<30> parseUsername(const std::string& source);
int parsePrivilege(const std::string& source);
std::vector<FixedString<60>> splitKeywords(const FixedString<60>& keywords);