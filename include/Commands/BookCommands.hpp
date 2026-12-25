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
    void fillOperation(Operation& op, Server& server) const override;
};

class ModifyCommand : public Command {
   private:
    BookChanges changes;

   public:
    ModifyCommand(const BookChanges& changes) : changes(changes) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ModifyCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class ShowCommand : public Command {
   private:
    BookFilter filter;

   public:
    ShowCommand(const BookFilter& filter) : filter(filter) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ShowCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class BuyCommand : public Command {
   private:
    FixedString<20> isbn;
    size_t quantity;

   public:
    BuyCommand(const FixedString<20>& isbn, size_t quantity)
        : isbn(isbn), quantity(quantity) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~BuyCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class ImportCommand : public Command {
   private:
    size_t quantity;
    size_t cost;

   public:
    ImportCommand(size_t quantity, size_t cost)
        : quantity(quantity), cost(cost) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ImportCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};