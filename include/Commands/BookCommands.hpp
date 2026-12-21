#pragma once
#include "Command.hpp"

class SelectCommand : public Command {
   private:
    FixedString<20> isbn;

   public:
    SelectCommand(FixedString<20> isbn) : isbn(isbn) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~SelectCommand() override;
};