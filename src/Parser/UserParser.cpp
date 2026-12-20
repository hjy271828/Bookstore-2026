#include "../../include/Parser/UserParser.hpp"
#include "../../include/Utils.hpp"
#include "../../include/Exception.hpp"

std::unique_ptr<Command> UserParser::parseLogin(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size - 1 > 2 || token_size - 1 < 1) {
        throw Error("Invalid");
    }

    FixedString<30> userID = parseUserID((*(tokens.get())).text);

    std::optional<FixedString<30>> password = std::nullopt;
    if (tokens.size() == 3) {
        password = parsePassword((*(tokens.get())).text);
    }

    return std::make_unique<LoginCommand>(userID, password);
}
std::unique_ptr<Command> UserParser::parseLogout(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 1) {
        throw Error("Invalid");
    }

    return std::make_unique<LogoutCommand>();
}
std::unique_ptr<Command> UserParser::parseRegister(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 4) {
        throw Error("Invalid");
    }
    FixedString<30> userID = parseUserID((*(tokens.get())).text);
    FixedString<30> password = parsePassword((*(tokens.get())).text);
    FixedString<30> username = parseUsername((*(tokens.get())).text);
    return std::make_unique<RegisterCommand>(userID, password, username);
}
std::unique_ptr<Command> UserParser::parsePasswd(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size - 1 > 3 || token_size - 1 < 2) {
        throw Error("Invalid");
    }
    FixedString<30> userID = parseUserID((*(tokens.get())).text);
    std::optional<FixedString<30>> curPassword = std::nullopt;
    FixedString<30> NewPassword;
    if (token_size == 4) {
        curPassword = parsePassword((*(tokens.get())).text);
    }
    NewPassword = parsePassword((*(tokens.get())).text);
    return std::make_unique<PasswdCommand>(userID, curPassword, NewPassword);
}
std::unique_ptr<Command> UserParser::parseUserAdd(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 5) {
        throw Error("Invalid");
    }
    FixedString<30> userID = parseUserID((*(tokens.get())).text);
    FixedString<30> password = parsePassword((*(tokens.get())).text);
    int privilege = parsePrivilege((*(tokens.get())).text);
    FixedString<30> username = parseUsername((*(tokens.get())).text);
    return std::make_unique<UserAddCommand>(userID, password, privilege,
                                            username);
}
std::unique_ptr<Command> UserParser::parseDelete(TokenStream& tokens) {
    int token_size = tokens.size();
    if (token_size != 2) {
        throw Error("Invalid");
    }
    return std::make_unique<DeleteCommand>(parseUserID((*(tokens.get())).text));
}

std::unique_ptr<Command> UserParser::parse(TokenStream& tokens) {
    const Token* first_token = tokens.get();
    switch ((*first_token).type) {
        case TokenType::SU:
            return parseLogin(tokens);
        case TokenType::LOGOUT:
            return parseLogout(tokens);
        case TokenType::REGISTER:
            return parseRegister(tokens);
        case TokenType::PASSWD:
            return parsePasswd(tokens);
        case TokenType::USERADD:
            return parseUserAdd(tokens);
        case TokenType::DELETE:
            return parseDelete(tokens);
        default:
            throw Error("Invalid");
    }
}