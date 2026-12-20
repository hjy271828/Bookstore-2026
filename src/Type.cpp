#include "Type.hpp"
#include <cstring>

template <int capacity>
FixedString<capacity>::FixedString() {}

template <int capacity>
FixedString<capacity>::FixedString(const std::string& input_str) {
    int length = input_str.length();
    if (length + 1 > capacity) {
        return;
    }
    for (int i = 0; i < length; ++i) {
        str[i] = input_str[i];
    }
    str[length] = '\0';
};

template <int capacity>
FixedString<capacity>::FixedString(const Token& input_str) {
    FixedString(input_str.text);
};

template <int capacity>
void FixedString<capacity>::operator=(const std::string& input_str) {
    int length = input_str.length();
    if (length + 1 > capacity) {
        return;
    }
    for (int i = 0; i < length; ++i) {
        str[i] = input_str[i];
    }
    str[length] = '\0';
};

template <int capacity>
bool FixedString<capacity>::operator==(const std::string& another) const {
    int length = another.length();
    if (length != size()) {
        return false;
    }
    for (int i = 0; i < length; ++i) {
        if (str[i] != another[i]) {
            return false;
        }
    }
    return true;
};

template <int capacity>
char& FixedString<capacity>::operator[](std::size_t i) {
    return str[i];
}

template <int capacity>
const char& FixedString<capacity>::operator[](std::size_t i) const {
    return str[i];
}

template <int capacity>
bool FixedString<capacity>::operator==(const FixedString& another) const {
    if (size() != another.size()) {
        return false;
    }
    int length = size();
    for (int i = 0; i < length; ++i) {
        if (str[i] != another[i]) {
            return false;
        }
    }
    return true;
};

template <int capacity>
bool FixedString<capacity>::operator!=(const FixedString& another) const {
    return !((*this) == another);
};

template <int capacity>
bool FixedString<capacity>::operator<(const FixedString& another) const {
    int length1 = size();
    int length2 = another.size();
    int compared_len = (length1 < length2) ? length1 : length2;
    for (int i = 0; i < compared_len; ++i) {
        if (str[i] != another.str[i]) {
            return str[i] < another.str[i];
        }
    }
    return length1 < length2;
};

template <int capacity>
bool FixedString<capacity>::operator>(const FixedString& another) const {
    return another < (*this);
};

template <int capacity>
bool FixedString<capacity>::operator>=(const FixedString& another) const {
    return !((*this) < another);
};

template <int capacity>
bool FixedString<capacity>::operator<=(const FixedString& another) const {
    return !((*this) > another);
};

template <int capacity>
int FixedString<capacity>::size() const {
    return strlen(str);
};

template class FixedString<30>;