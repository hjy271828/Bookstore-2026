#pragma once
#include <memory>
#include "Commands/UserCommands.hpp"
#include "Token.hpp"
class UserParser {
   private:
    static std::unique_ptr<Command> parseLogin(TokenStream& tokens);
    static std::unique_ptr<Command> parseLogout(TokenStream& tokens);
    static std::unique_ptr<Command> parseRegister(TokenStream& tokens);
    static std::unique_ptr<Command> parsePasswd(TokenStream& tokens);
    static std::unique_ptr<Command> parseUserAdd(TokenStream& tokens);
    static std::unique_ptr<Command> parseDelete(TokenStream& tokens);

   public:
    static std::unique_ptr<Command> parse(TokenStream& tokens);
};