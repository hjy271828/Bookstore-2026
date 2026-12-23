#pragma once
#include "Type.hpp"
#include "Commands/LogCommands.hpp"

class LogParser {
   private:
    static std::unique_ptr<Command> parseShowFinance(TokenStream& tokens);
    static std::unique_ptr<Command> parseReport(TokenStream& tokens);
    static std::unique_ptr<Command> parseLog(TokenStream& tokens);

   public:
    static std::unique_ptr<Command> parse(TokenStream& tokens);
};