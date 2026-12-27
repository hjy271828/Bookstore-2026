#include "Server.hpp"
#include "Exception.hpp"
#include "Parser/UserParser.hpp"
#include "Parser/BookParser.hpp"
#include "Parser/LogParser.hpp"

UsersManager& Server::user() { return users_manager_; }
BooksManager& Server::book() { return books_manager_; }
LogManager& Server::log() { return logs_manager_; }

void Server::run(std::istream& input) {
    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        Operation new_operation{};
        new_operation.type = CommandType::UNKNOWN;
        new_operation.opNo = logs_manager_.nextOperationNo();
        if (users_manager_.isGuest()) {
            new_operation.userID = FixedString<30>("Guest");
        } else {
            new_operation.userID = users_manager_.curUserID();
        }
        new_operation.privilege = users_manager_.cur_privilege();
        new_operation.success = false;
        try {
            TokenStream new_tokens(Lexer_.tokenize(line));
            if (new_tokens.empty()) {
                continue;
            }
            TokenType first_token_type = new_tokens.peek()->type;
            if (first_token_type == TokenType::QUIT ||
                first_token_type == TokenType::EXIT) {
                if (new_tokens.size() != 1) {
                    throw Error("Invalid");
                }
                return;
            }
            dispatch(new_tokens, new_operation);
            new_operation.success = true;
        } catch (const Error& e) {
            std::cout << e.message() << "\n";
        }
        logs_manager_.addOperation(new_operation);
    }
}

void Server::dispatch(TokenStream& tokens, Operation& operation) {
    TokenType first_token_type = tokens.peek()->type;
    Token second_token;
    std::unique_ptr<Command> cur_command;
    switch (first_token_type) {
        case TokenType::SU:
        case TokenType::LOGOUT:
        case TokenType::REGISTER:
        case TokenType::PASSWD:
        case TokenType::USERADD:
        case TokenType::DELETE:
            cur_command = UserParser::parse(tokens);
            break;
        case TokenType::SELECT:
        case TokenType::BUY:
        case TokenType::IMPORT:
        case TokenType::MODIFY:
            cur_command = BookParser::parse(tokens);
            break;
        case TokenType::SHOW:
            if (tokens.size() < 2) {
                cur_command = BookParser::parse(tokens);
                break;
            }
            second_token = tokens.data()[1];
            if (second_token.text == "finance") {
                cur_command = LogParser::parse(tokens);
                break;
            } else {
                cur_command = BookParser::parse(tokens);
                break;
            }
        case TokenType::REPORT:
        case TokenType::LOG:
            cur_command = LogParser::parse(tokens);
            break;
        case TokenType::UNKNOWN:
            throw Error("Invalid");
        default:
            throw Error("Invalid");
    }
    cur_command->fillOperation(operation, *this);
    if (users_manager_.cur_privilege() < cur_command->requiredPrivilege()) {
        throw Error("Invalid");
    }
    cur_command->execute(*this);
}
