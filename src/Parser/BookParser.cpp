#include "Parser/BookParser.hpp"
#include "Exception.hpp"
#include "Utils.hpp"

std::unique_ptr<Command> BookParser::parseSelect(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 2) {
        throw Error("Invalid");
    }
    FixedString<20> isbn = parseISBN(tokens.get()->text);
    return std::make_unique<SelectCommand>(isbn);
}
std::unique_ptr<Command> BookParser::parseModify(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size < 2 || token_size > 6) {
        throw Error("Invalid");
    }
    BookChanges changes;
    while (!tokens.empty()) {
        std::pair<BookFilterType, std::string> cur_option =
            parseOption(tokens.get()->text);
        switch (cur_option.first) {
            case BookFilterType::ISBN:
                if (changes.isbn.has_value()) {
                    throw Error("Invalid");
                }
                changes.isbn = parseISBN(cur_option.second);
                break;
            case BookFilterType::BOOKNAME:
                if (changes.bookName.has_value()) {
                    throw Error("Invalid");
                }
                changes.bookName = parseBookName(cur_option.second);
                break;
            case BookFilterType::AUTHOR:
                if (changes.author.has_value()) {
                    throw Error("Invalid");
                }
                changes.author = parseAuthor(cur_option.second);
                break;
            case BookFilterType::KEYWORD:
                if (changes.keyword.has_value()) {
                    throw Error("Invalid");
                }
                changes.keyword = parseKeyword(cur_option.second);
                break;
            case BookFilterType::PRICE:
                if (changes.price.has_value()) {
                    throw Error("Invalid");
                }
                changes.price = parseMoney(cur_option.second);
                break;
            default:
                throw Error("Invalid");
        }
    }
    return std::make_unique<ModifyCommand>(changes);
}
std::unique_ptr<Command> BookParser::parseBuy(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 3) {
        throw Error("Invalid");
    }
    FixedString<20> isbn = parseISBN(tokens.get()->text);
    size_t quantity = parseQuantity(tokens.get()->text);
    return std::make_unique<BuyCommand>(isbn, quantity);
}
std::unique_ptr<Command> BookParser::parseImport(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 3) {
        throw Error("Invalid");
    }
    size_t quantity = parseQuantity(tokens.get()->text);
    size_t total_cost = parseMoney(tokens.get()->text);
    if (total_cost <= 0) {
        throw Error("Invalid");
    }
    return std::make_unique<ImportCommand>(quantity, total_cost);
}
std::unique_ptr<Command> BookParser::parseShow(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size < 1 || token_size > 2) {
        throw Error("Invalid");
    }
    BookFilter filter;
    if (token_size == 1) {
        filter.filterType = BookFilterType::ALL;
        return std::make_unique<ShowCommand>(filter);
    } else {
        std::pair<BookFilterType, std::string> cur_option =
            parseOption(tokens.get()->text);
        if (cur_option.first == BookFilterType::PRICE) {
            throw Error("Invalid");
        }
        filter.filterType = cur_option.first;
        switch (cur_option.first) {
            case BookFilterType::ISBN:
                filter.value = parseISBN(cur_option.second);
                break;
            case BookFilterType::BOOKNAME:
                filter.value = parseBookName(cur_option.second);
                break;
            case BookFilterType::AUTHOR:
                filter.value = parseAuthor(cur_option.second);
                break;
            case BookFilterType::KEYWORD:
                filter.value = parseKeyword(cur_option.second);
                break;
            default:
                throw Error("Invalid");
        }
        return std::make_unique<ShowCommand>(filter);
    }
}


std::unique_ptr<Command> BookParser::parse(TokenStream& tokens) {
    const Token* first_token = tokens.get();
    switch ((*first_token).type) {
        case TokenType::SELECT:
            return parseSelect(tokens);
        case TokenType::MODIFY:
            return parseModify(tokens);
        case TokenType::BUY:
            return parseBuy(tokens);
        case TokenType::IMPORT:
            return parseImport(tokens);
        case TokenType::SHOW:
            return parseShow(tokens);
        default:
            throw Error("Invalid");
    }
}


std::pair<BookFilterType, std::string> BookParser::parseOption(
    const std::string& source) {
    int length = source.length();
    auto equal_pos = source.find('=');
    if (equal_pos == std::string::npos) {
        throw Error("Invalid");
    }
    if (equal_pos == length - 1 || equal_pos == 0) {
        throw Error("Invalid");
    }
    std::string key = source.substr(0, equal_pos);
    std::string value = source.substr(equal_pos + 1, length - 1 - equal_pos);
    int value_len = length - 1 - equal_pos;
    BookFilterType type;
    if (key == "-ISBN") {
        type = BookFilterType::ISBN;
    } else if (key == "-name") {
        type = BookFilterType::BOOKNAME;
    } else if (key == "-author") {
        type = BookFilterType::AUTHOR;
    } else if (key == "-keyword") {
        type = BookFilterType::KEYWORD;
    } else if (key == "-price") {
        type = BookFilterType::PRICE;
    } else {
        throw Error("Invalid");
    }
    if (type == BookFilterType::KEYWORD || type == BookFilterType::AUTHOR ||
        type == BookFilterType::BOOKNAME) {
        if (value_len < 3) {
            throw Error("Invalid");
        }
        if (value[0] != '"' || value[value_len - 1] != '"') {
            throw Error("Invalid");
        }
        value = value.substr(1, value_len - 2);
    }
    return std::make_pair(type, value);
}