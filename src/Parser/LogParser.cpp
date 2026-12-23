#include "Parser/LogParser.hpp"
#include "Exception.hpp"
#include "Utils.hpp"

std::unique_ptr<Command> LogParser::parseShowFinance(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size < 2 || token_size > 3) {
        throw Error("Invalid");
    }
    std::optional<size_t> count = std::nullopt;
    if (token_size == 3) {
        count = parseCount(tokens.get()->text);
    }
    return std::make_unique<ShowFinanceCommand>(count);
}

std::unique_ptr<Command> LogParser::parseReport(TokenStream& tokens) {
    if (tokens.size() != 2) {
        throw Error("Invalid");
    }
    const Token* second_token = tokens.get();
    if (second_token->text == "finance") {
        return std::make_unique<ReportFinanceCommand>();
    } else if (second_token->text == "employee") {
        return std::make_unique<ReportEmployeeCommand>();
    } else {
        throw Error("Invalid");
    }
}
std::unique_ptr<Command> LogParser::parseLog(TokenStream& tokens) {
    return std::make_unique<LogCommand>();
}

std::unique_ptr<Command> LogParser::parse(TokenStream& tokens) {
    const Token* first_token = tokens.get();
    const Token* second_token;
    switch ((*first_token).type) {
        case TokenType::SHOW:
            if (tokens.size() < 2) {
                throw Error("Invalid");
            }
            second_token = tokens.get();
            if (second_token->text != "finance") {
                throw Error("Invalid");
            }
            return parseShowFinance(tokens);
        case TokenType::LOG:
            return parseLog(tokens);
        case TokenType::REPORT:
            return parseReport(tokens);
        default:
            throw Error("Invalid");
    }
}