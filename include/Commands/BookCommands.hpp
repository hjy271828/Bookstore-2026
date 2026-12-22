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
};

class ImportCommand : public Command {
   private:
    int bookNo;
    size_t quantity;
    size_t cost;

   public:
    ImportCommand(int bookNo, size_t quantity, size_t cost)
        : bookNo(bookNo), quantity(quantity), cost(cost) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ImportCommand() override;
};