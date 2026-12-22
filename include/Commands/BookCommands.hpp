#pragma once
#include "Command.hpp"

class SelectCommand : public Command {
   private:
    FixedString<20> isbn;

   public:
    SelectCommand(const FixedString<20>& isbn) : isbn(isbn) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~SelectCommand() override;
};

class ModifyCommand : public Command {
   private:
    BookChanges changes;

   public:
    ModifyCommand(const BookChanges& changes) : changes(changes) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ModifyCommand() override;
};

class ShowCommand : public Command {
   private:
    BookFilter filter;

   public:
    ShowCommand(const BookFilter& filter) : filter(filter) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ShowCommand() override;
};