#pragma once
#include "Commands/BookCommands.hpp"

class BookParser {
   private:
    static std::unique_ptr<Command> parseSelect(TokenStream& tokens);
    static std::unique_ptr<Command> parseShow(TokenStream& tokens);
    static std::unique_ptr<Command> parseModify(TokenStream& tokens);
    static std::unique_ptr<Command> parseBuy(TokenStream& tokens);
    static std::unique_ptr<Command> parseImport(TokenStream& tokens);
    static std::pair<BookFilterType, std::string> parseOption(
        const std::string& source);

   public:
    static std::unique_ptr<Command> parse(TokenStream& tokens);
};